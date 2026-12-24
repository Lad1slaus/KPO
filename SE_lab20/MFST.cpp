#include "stdafx.h"

using namespace MFST;

#define NS(n)   GRB::Rule::Chain::N(n)
#define TS(n)   GRB::Rule::Chain::T(n)
#define ISNS(n) GRB::Rule::Chain::isN(n)

#ifdef LAB20_MFST_TRACE
int  FST_TRACE_n = -1;
char rbuf[205], sbuf[205], lbuf[1024];

#define MFST_TRACE1         std::cout<<std::setw(4)<<std::left<<++FST_TRACE_n<<": " \
                            <<std::setw(20)<<std::left<<rule.getCRule(rbuf,nrulechain) \
                            <<std::setw(30)<<std::left<<getCLenta(lbuf, lenta_position) \
                            <<std::setw(20)<<std::left<<getCSt(sbuf) \
                            <<std::endl;
#define MFST_TRACE2         std::cout<<std::setw(4)<<std::left<< FST_TRACE_n<<": " \
                            <<std::setw(20)<<std::left<<" " \
                            <<std::setw(30)<<std::left<<getCLenta(lbuf, lenta_position) \
                            <<std::setw(20)<<std::left<<getCSt(sbuf) \
                            <<std::endl;
#define MFST_TRACE3         std::cout<<std::setw(4)<<std::left<< ++FST_TRACE_n<<": " \
                            <<std::setw(20)<<std::left<<" " \
                            <<std::setw(30)<<std::left<<getCLenta(lbuf, lenta_position) \
                            <<std::setw(20)<<std::left<<getCSt(sbuf) \
                            <<std::endl;
#define MFST_TRACE4(c)      std::cout<<std::setw(4)<<std::left<< ++FST_TRACE_n<<": "<<std::setw(20)<<std::left<<c<<std::endl;
#define MFST_TRACE5(c)      std::cout<<std::setw(4)<<std::left<<  FST_TRACE_n<<": "<<std::setw(20)<<std::left<<c<<std::endl;
#define MFST_TRACE6(c,k)    std::cout<<std::setw(4)<<std::left<<  FST_TRACE_n<<": "<<std::setw(20)<<std::left<<c<<k<<std::endl;
#else
#define MFST_TRACE1
#define MFST_TRACE2
#define MFST_TRACE3
#define MFST_TRACE4(c)
#define MFST_TRACE5(c)
#define MFST_TRACE6(c,k)
#endif

MfstState::MfstState()
{
    lenta_position = 0;
    nrule = -1;
    nrulechain = -1;
};
MfstState::MfstState(short pposition, MFSTSTSTACK pst, short pnrule, short pnrulechain)
{
    lenta_position = pposition;
    st = pst;
    nrule = pnrule;
    nrulechain = pnrulechain;
};
Mfst::MfstDiagnosis::MfstDiagnosis()
{
    lenta_position = -1;
    rc_step = SURPRISE;
    nrule = -1;
    nrule_chain = -1;
};
Mfst::MfstDiagnosis::MfstDiagnosis(short plenta_position, RC_STEP prc_step, short pnrule, short pnrule_chain)
{
    lenta_position = plenta_position;
    rc_step = prc_step;
    nrule = pnrule;
    nrule_chain = pnrule_chain;
};
Mfst::Mfst() { lenta = 0; lenta_size = lenta_position = 0; nrule = nrulechain = -1; };
Mfst::Mfst(LEX::LEX plex, GRB::Greibach pgrebach)
{
    grebach = pgrebach;
    lex = plex;
    lenta = new short[lenta_size = lex.lextable.size];
    for (int k = 0; k < lenta_size; k++) lenta[k] = TS(lex.lextable.table[k].lexema[0]);
    lenta_position = 0;
    nrule = -1;
    nrulechain = -1;
    st.push(grebach.stbottomT);
    st.push(grebach.startN);
};

Mfst::RC_STEP Mfst::step()
{
    RC_STEP rc = SURPRISE;
    if (lenta_position < lenta_size)
    {
        if (ISNS(st.top()))
        {
            GRB::Rule rule;
            if ((nrule = grebach.getRule(st.top(), rule)) >= 0)
            {
                GRB::Rule::Chain chain;
                if ((nrulechain = rule.getNextChain(lenta[lenta_position], chain, nrulechain + 1)) >= 0)
                {
                    MFST_TRACE1
                    savestate();  consume_frame();  st.pop();  push_chain(chain);  rc = NS_OK;
                    MFST_TRACE2
                }
                else
                {
                    MFST_TRACE4("TNS_NORULECHAIN/NS_NORULE")
                    savediagnosis(NS_NORULECHAIN); rc = reststate() ? NS_NORULECHAIN : NS_NORULE;
                }
            }
            else rc = NS_ERROR;
        }
        else if ((st.top() == lenta[lenta_position]))
        {
            lenta_position++;  st.pop();  nrulechain = -1;  consume_frame();  rc = TS_OK;
            MFST_TRACE3
        }
        else
        {
            short erule = nrule;
            short echain = nrulechain;
            if (!chainframes.empty())
            {
                erule = chainframes.top().nrule;
                echain = chainframes.top().nrulechain;
            }
            MFST_TRACE4("TS_NOK/NS_NORULECHAIN")
            savediagnosis(TS_NOK, erule, echain);
            rc = reststate() ? TS_NOK : NS_NORULECHAIN;
        }
    }
    else { rc = LENTA_END;  MFST_TRACE4("LENTA_END") }
    return rc;
};

bool Mfst::push_chain(GRB::Rule::Chain chain)
{

    chainframes.push(MfstChainFrame(nrule, nrulechain, chain.size));
    for (int k = chain.size - 1; k >= 0; k--) st.push(chain.nt[k]);
    return true;
};

void Mfst::consume_frame()
{
    if (chainframes.empty())
        return;

    MfstChainFrame& frame = chainframes.top();
    frame.remaining--;

    if (frame.remaining <= 0)
        chainframes.pop();
};

bool Mfst::savestate()
{
    MfstState state(lenta_position, st, nrule, nrulechain);
    state.chainframes = chainframes;
    storestate.push(state);
    MFST_TRACE6("SAVESTATE:", storestate.size());
    return true;
};

bool Mfst::reststate()
{
    bool rc = false;
    MfstState state;
    if (rc = (storestate.size() > 0))
    {
        state = storestate.top();
        lenta_position = state.lenta_position;
        st = state.st;
        chainframes = state.chainframes;
        nrule = state.nrule;
        nrulechain = state.nrulechain;
        storestate.pop();
        MFST_TRACE5("RESTSTATE")
        MFST_TRACE2
    }
    return rc;
};

bool Mfst::savediagnosis(RC_STEP prc_step)
{
    return savediagnosis(prc_step, nrule, nrulechain);
};

bool Mfst::savediagnosis(RC_STEP prc_step, short pnrule, short pnrulechain)
{
    short k = 0;

    // массив хранится в порядке убывания позиции ленты
    while (k < MFST_DIAGN_NUMBER && diagnosis[k].lenta_position > lenta_position)
        ++k;

    if (k >= MFST_DIAGN_NUMBER)
        return false; // позиция раньше трёх уже сохранённых — не интересна

    if (diagnosis[k].lenta_position == lenta_position)
        return false; // для одной позиции сохраняем только первый (достоверный) сбой

    for (short j = MFST_DIAGN_NUMBER - 1; j > k; --j)
        diagnosis[j] = diagnosis[j - 1];

    diagnosis[k] = MfstDiagnosis(lenta_position, prc_step, pnrule, pnrulechain);
    return true;
};

bool Mfst::start()
{
    bool rc = false;
    RC_STEP rc_step = SURPRISE;
    char buf[MFST_DIAGN_MAXSIZE];
    rc_step = step();
    while (rc_step == NS_OK || rc_step == NS_NORULECHAIN || rc_step == TS_OK || rc_step == TS_NOK) rc_step = step();

    switch (rc_step)
    {
    case LENTA_END:         MFST_TRACE4("------>LENTA_END") rc = true; break;
    case NS_NORULE:         MFST_TRACE4("------>NS_NORULE")
        std::cout << "------------------------------------------------------------------" << std::endl;
        if (diagnosis[0].lenta_position >= 0)
        {
            const short worst = diagnosis[0].lenta_position;
            for (short i = 0; i < MFST_DIAGN_NUMBER; i++)
            {
                if (diagnosis[i].lenta_position != worst)
                    continue;
                const char* message = getDiagnosis(i, buf);
                if (message != nullptr && message[0] != '\0')
                    std::cout << message << std::endl;
            }
        }
        break;
    case NS_NORULECHAIN:    MFST_TRACE4("------>NS_NORULECHAIN") break;
    case NS_ERROR:          MFST_TRACE4("------>NS_ERROR") break;
    case SURPRISE:          MFST_TRACE4("------>SURPRISE") break;
    }
    return rc;
};

char* Mfst::getCSt(char* buf)
{
    for (int k = (signed)st.size() - 1; k >= 0; --k)
    {
        short p = st.c[k];
        buf[st.size() - 1 - k] = GRB::Rule::Chain::alphabet_to_char(p);
    }
    buf[st.size()] = 0x00;
    return buf;
};

char* Mfst::getCLenta(char* buf, short pos, short n)
{
    short i, k = (pos + n < lenta_size) ? pos + n : lenta_size;
    for (i = pos; i < k; i++) buf[i - pos] = GRB::Rule::Chain::alphabet_to_char(lenta[i]);
    buf[i - pos] = 0x00;
    return buf;
};

char* Mfst::getDiagnosis(short n, char* buf)
{
    char* rc = (char*)"";
    int errid = 0;
    int lpos = -1;
    if (n < MFST_DIAGN_NUMBER && (lpos = diagnosis[n].lenta_position) >= 0)
    {
        errid = grebach.getRule(diagnosis[n].nrule).iderror;
        Error::ERROR err = Error::geterror(errid);
        sprintf_s(buf, MFST_DIAGN_MAXSIZE, "%d: строка %d, %s", err.id, lex.lextable.table[lpos].sn, err.message);
        rc = buf;
    }
    return rc;
};

