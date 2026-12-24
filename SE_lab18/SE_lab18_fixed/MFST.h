#pragma once

#include <stack>
#include <iostream>
#include <iomanip>
#include "Error.h"
#include "GRB.h"
#include "Lex.h"

#define MFST_DIAGN_MAXSIZE   2*ERROR_MAXSIZE_MESSAGE
#define MFST_DIAGN_NUMBER    3

class MFSTSTSTACK : public std::stack<short> // стек автомата
{
public:
    using std::stack<short>::c;
};

namespace MFST
{
    struct MfstChainFrame
    {
        short nrule;       // номер правила, содержащего цепочку
        short nrulechain;  // номер цепочки в правиле
        short remaining;   // сколько символов цепочки ещё не разобрано

        MfstChainFrame()
        {
            nrule = -1;
            nrulechain = -1;
            remaining = 0;
        }
        MfstChainFrame(short pnrule, short pnrulechain, short premaining)
        {
            nrule = pnrule;
            nrulechain = pnrulechain;
            remaining = premaining;
        }
    };

    typedef std::stack<MfstChainFrame> MFSTCHAINSTACK;

    struct MfstState
    {
        short lenta_position; 
        short nrule; 
        short nrulechain; 
        MFSTSTSTACK st;
        MFSTCHAINSTACK chainframes;
        MfstState();
        MfstState(
            short pposition, 
            MFSTSTSTACK pst, 
            short pnrule, 
            short pnrulechain 
        );
    };

    typedef std::stack<MfstState> MFSTSTATE;

    struct Mfst 
    {
        enum RC_STEP  
        {
            NS_OK, // найдено правило и цепочка
            NS_NORULE, // не найдено правило грамматики
            NS_NORULECHAIN, // не найдена подходящая цепочка правила
            NS_ERROR, // неизвестный нетерминальный символ грамматики
            TS_OK,
            TS_NOK,
            LENTA_END, 
            SURPRISE 
        };

        struct MfstDiagnosis 
        {
            short   lenta_position; 
            RC_STEP rc_step;  
            short   nrule;
            short   nrule_chain;  
            MfstDiagnosis();
            MfstDiagnosis(    
                short plenta_position,   
                RC_STEP prc_step,   
                short pnrule, 
                short pnrule_chain   
            );
        } diagnosis[MFST_DIAGN_NUMBER];  

        GRBALPHABET* lenta; 
        short lenta_position; 
        short nrule;       
        short nrulechain;          
        short lenta_size; 
        GRB::Greibach grebach; 
        LEX::LEX lex;  
        MFSTSTSTACK st;  
        MFSTCHAINSTACK chainframes; // стек активных цепочек грамматики
        MFSTSTATE storestate;  
        Mfst();
        Mfst(
            LEX::LEX plex,    
            GRB::Greibach pgrebach   
        );
        char* getCSt(char* buf);  
        char* getCLenta(char* buf, short pos, short n = 25); 
        char* getDiagnosis(short n, char* buf);  
        bool savestate(); 
        bool reststate();  
        bool push_chain(
            GRB::Rule::Chain chain   
        );
        void consume_frame();
        RC_STEP step();  
        bool start();   
        bool savediagnosis(
            RC_STEP prrc_step   
        );
        bool savediagnosis(
            RC_STEP prrc_step,
            short   pnrule,
            short   pnrulechain
        );

    };
}

#define MFST_TRACE_START    std::cout<<std::setw(4)<<std::left<<"Шаг"<<":" \
                            <<std::setw(20)<<std::left<<" Правило" \
                            <<std::setw(30)<<std::left<<" Входная лента" \
                            <<std::setw(20)<<std::left<<" Стек" \
                            <<std::endl;
