import argparse
from pathlib import Path
import re
import subprocess
import tempfile


def main():
    parser = argparse.ArgumentParser(description="Проверка лабораторной № 21")
    parser.add_argument("configuration", nargs="?", choices=("Debug", "Release"), default="Debug")
    args = parser.parse_args()

    root = Path(__file__).resolve().parent
    build = root / "build" / "Win32" / args.configuration
    compiler = build / "SE_Lab21.exe"
    if not compiler.is_file():
        parser.error(f"Сначала соберите {compiler}")

    manifest = root / "tests" / "cases.txt"
    cases = [
        line.split()
        for line in manifest.read_text(encoding="utf-8").splitlines()
        if line and not line.startswith("#")
    ]
    passed = 0
    with tempfile.TemporaryDirectory(prefix="lab21-", dir=build) as directory:
        work = Path(directory)
        for name, exit_code, code in cases:
            log = work / "case.log"
            output = work / "case.asm"
            log.unlink(missing_ok=True)
            output.unlink(missing_ok=True)
            result = subprocess.run(
                [str(compiler), f"-in:{root / 'tests' / name}", f"-out:{output}", f"-log:{log}"],
                capture_output=True,
                encoding="utf-8",
                errors="replace",
                timeout=20,
            )
            diagnostics = re.findall(r"\[((?:E|W)\d{3})\]", result.stderr)
            trace = log.read_text(encoding="utf-8-sig") if log.is_file() else ""
            generated = output.read_text(encoding="utf-8") if output.is_file() else ""
            reached_semantics = "---- Семантический анализ ----" in trace
            reached_poliz = "---- Обратная польская запись ----" in trace
            reached_generator = "---- Результат генерации кода MASM x86 ----" in trace
            if exit_code == "0":
                stages_match = (
                    reached_semantics and reached_poliz and reached_generator
                    and "Семантических ошибок не обнаружено" in result.stdout
                    and ".model flat, c" in generated
                )
            else:
                stages_match = (
                    reached_semantics == code.startswith("E3")
                    and not reached_poliz and not reached_generator
                    and f"[{code}]" in generated
                    and ".model flat, c" not in generated
                )
            expected_diagnostics = [] if code == "-" else [code]
            ok = result.returncode == int(exit_code) and diagnostics == expected_diagnostics and stages_match
            passed += ok
            print(f"{'OK' if ok else 'FAIL':4} {name} ({code})")
            if not ok:
                print(f"  Код возврата {result.returncode}, диагностика {diagnostics}, этапы {stages_match}")
                print(result.stderr.strip())

    print(f"Пройдено {passed}/{len(cases)}")
    return 0 if passed == len(cases) else 1


if __name__ == "__main__":
    raise SystemExit(main())
