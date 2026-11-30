#include <cstddef>
#include<iostream>
#include<cstdio>
#include<cstring>
#include<cmath>
class BaseJudger {
public:
    BaseJudger (size_t time_limit , size_t memory_limit ,
                const char *answer):time_limit_(time_limit),memory_limit_((memory_limit)){
        size_t lens = strlen(answer);
        answer_ = new char[lens+1];
        for (size_t i =0;i<lens;i++){
            answer_[i]=answer[i];
        }
        answer_[lens]='\0';
        score_ = 0;
    }

    virtual void Submit (size_t time , size_t memory , const char *output) = 0;

    size_t GetScore () const { return score_; }

    virtual ~BaseJudger () {
        delete [] answer_;
    };

protected:
    char *answer_;
    const size_t time_limit_;
    const size_t memory_limit_;
    size_t score_;

    virtual bool CheckAnswer (const char *output) const {
        // the output must equal to the answer
        return strcmp(answer_ , output) == 0;
    }
};


class OIJudger :public BaseJudger{
private:
    bool commited = false;
public:
    OIJudger(size_t time_limit , size_t memory_limit ,
                const char *answer):BaseJudger(time_limit,memory_limit,answer){}
    

    bool CheckAnswer (const char *output) const override{
        size_t i,j,leni,lenj;
        i=j=0;
        leni=strlen(output);
        lenj=strlen(answer_);
        while (i!= leni && j!=lenj) {
            if (output[i]!='\n' && answer_[j]!='\n'){
                if (output[i]!=answer_[j]) return false;
                i++;j++;
            }
            else if (output[i]==answer_[j]){
                i++;j++;
            }
            else if (output[i]=='\n'){
                if (answer_[j]==' '){
                    j++;
                }
                else return false;
            }
            else{
                if (output[i]==' '){
                    i++;
                }
                else return false;
            }
        }
        while (i!=leni){
            if (output[i] == ' ') i++;
            else return false;
        }
        while (j!=lenj){
            if (answer_[j]==' ') j++;
            else return false;
        }
        return true;
    }
    void Submit (size_t time , size_t memory , const char *output) override{
        if (commited) score_ = 0;
        else if (CheckAnswer(output) && time <= time_limit_ && memory <= memory_limit_){
            score_ = 100;
            commited = true;
        }
    }
};

class ICPCJudger :public BaseJudger{
public:
    ICPCJudger(size_t time_limit , size_t memory_limit ,
                const char *answer):BaseJudger(time_limit,memory_limit,answer){}
    void Submit (size_t time , size_t memory , const char *output) override{
        if (CheckAnswer(output) && time <= time_limit_ && memory <= memory_limit_){
            score_ = 100;
        }
    }
    
};

class SpacialJudger :public BaseJudger{
private:
    size_t full_score_time_;
    size_t full_score_memory_;
public:
    SpacialJudger(size_t time_limit , size_t memory_limit ,
                 size_t fst,size_t fsm,const char *answer):BaseJudger(time_limit,memory_limit,answer){
                    full_score_time_=fst;
                    full_score_memory_ = fsm;
                }
    void Submit (size_t time , size_t memory , const char *output) override{
        if (CheckAnswer(output)){
            size_t timescore;
            size_t memoryscore;
            if (time<=full_score_time_) timescore = 100;
            else if (time>=time_limit_) timescore = 0;
            else{
                timescore = 100*(time_limit_ - time)/(time_limit_ - full_score_time_);
            }
            if (memory<=full_score_memory_) memoryscore =100;
            else if (memory>=memory_limit_) memoryscore = 0;
            else{
                memoryscore=100*(memory_limit_-memory)/(memory_limit_-full_score_memory_);
            }
            size_t tmpscore;
            tmpscore=floor(timescore*memoryscore/(double)100);
            if (tmpscore>score_) score_ = tmpscore;
        }
    }
};