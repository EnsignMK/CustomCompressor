#include <iostream>
#include <unordered_map>
#include <vector>
#include <string>
#include <cmath>

using namespace std;


//Arithmetic encoder/decoder
//author:MK
//date:09/07/25
//version:1.0.0



struct char_stats
{
    char letter;
    double low;
    double high;
    double delta;

    void print(){
        cout <<"Letter:"<<letter<<" ";
        cout <<"Low:"<<low<<" ";
        cout <<"High:"<<high<<endl;

    }
    char_stats() : letter('\0'), low(0), high(0), delta(0) {}

    char_stats(char l, double lo, double hi)
        : letter(l), low(lo), high(hi), delta(hi - lo) {}


    
};


struct compress
{
    unordered_map<char,double> freq; //alpabat
    vector<char> insert_order;
    unordered_map<char,char_stats> stats;

    void build(string &chunk ){
        for(char c: chunk){
              
            if(freq.count(c)==0){
                insert_order.push_back(c);
            }
            freq[c]++;  
   

        }

        for(auto& i:freq ){
            i.second /=chunk.size(); //normalized

        }


    }

    
     void create(){ //init range
        double init =0;

        for( char i: insert_order){
            char_stats x(i,init,freq[i]+init);
            init+=freq[i];
            stats[i] =x;

        }

       

    }


vector<char_stats> rng(double low,double high ,double delta){
        double init =low;
        vector<char_stats> dubs;

        for(char c:insert_order){
            double st = stats[c].delta;
            double step = delta*st;
            dubs.push_back(char_stats(c,init,init+step));
            init+=step;


        }
        return dubs;




}

    double out(double low ,double high){
        double final = (low +high)/2;
        return final;

    }

     char where(double d){
        for(char c:insert_order){
            double a = stats[c].low;
            double b = stats[c].high;
            if(a<d && d<=b){
                return c;


            }
        }
        return '\0'; //if char does not found return null char

    }
    

    double encode(string &code){
        auto begin =stats[code[0]]; //first char of string

        double delta = begin.delta;
        double high =begin.high;
        double low =begin.low;


        for(int i=1;i<code.size();i++){
            char c= code[i];
            vector<char_stats> pay =rng(low,high,delta);
            for( auto j:pay){
                if(j.letter==c){
                    delta =j.delta;
                    high =j.high;
                    low = j.low;
                }


            }

        }
       //
        //cout <<out(low,high)<<endl;
        cout<<"low:"<<low<<" high:"<<high<<endl;
        return out(low,high);

    }


        string decode(double enco,int size){
        auto begin = stats[where(enco)];
        string base ="";

        double delta = begin.delta;
        double high =begin.high;
        double low =begin.low;
        vector<char> collect;
        collect.push_back(begin.letter);
         
        while(collect.size() <size){
            vector<char_stats> pay =rng(low,high,delta);
            for(auto j:pay){
                if(j.low <enco && enco <=j.high ){
                    delta =j.delta;
                    high =j.high;
                    low = j.low;
                    collect.push_back(j.letter);


                }


        }
     

        }


        cout<<" found:"<<where(enco)<<endl;
        for(int i=0;i<collect.size();i++){
            cout<<collect[i]<<endl;
            base+=collect[i];
        }


        return base;

    }

};

int main(int argc, char* argv[]){
    if(argc!=3){
        cout<<"two args required!"<<endl;
        cout<<"Usage: "<<argv[0] <<" 'Hello world'"<<" 'Hello'" <<endl;
        return 0;
    }

    string stat_model =argv[1]; 
    string plain_text =argv[2];

    cout<<stat_model<<" "<<plain_text<<endl;

    compress md;
    md.build(stat_model);
    md.create();

    double encoded = md.encode(plain_text);
    cout<<"encoded plain text:"<<encoded<<endl;
    
    string decoded = md.decode(encoded,plain_text.size());
    cout<<"decoded: "<<decoded<<endl;



    
    
}