#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <fstream>
#include <cmath>

using namespace std;

struct seq
{
    int num;
    double low;
    double high;
    double delta;


    void print(){
        cout <<"num:"<<num<<" ";
        cout <<"Low:"<<low<<" ";
        cout <<"High:"<<high<<endl;

    }

     seq() : num(0), low(0), high(0), delta(0) {}//default constructtor

    seq(int nm, double lo,double hi):
        num(nm),low(lo),high(hi),delta(hi-lo){}


};


struct compress
{
    unordered_map<int,double> freq;
    vector<int> insert_order;
    unordered_map<int,seq> stats;
    vector<int> file_buff;

    void build( string file_path){
        //open file and proces each byte
        ifstream myfile(file_path,ios::in| ios::binary);
        int ch;
        double counter=0;

        while((ch =myfile.get())!=EOF){
            counter++;
            

             if(freq.count(ch)==0){
                insert_order.push_back(ch);
            }
            freq[ch]++;
          
        }
        myfile.close();

        //normalize freq dict
        for(auto& i:freq){
            i.second /=counter;
        }






    }

    void create(){
        double init =0;

        for(int i:insert_order){
            seq x(i,init,freq[i]+init);
            init+=freq[i];
            stats[i]=x;
        }



    }


    void print_state(){
        for(auto& i:freq){
           cout <<"key:"<<i.first<<" value:"<<i.second<<endl;
        }
        for(auto&j:stats){
            j.second.print();
            
        }

    }



    vector<seq> rng(double low,double high ,double delta){
        double init=low;
        vector<seq> dubs;

        for( int c:insert_order){
            double st =stats[c].delta;
            double step =delta*st;
            dubs.push_back(seq(c,init,init+step));
            init+=step;
        }
        return dubs;
    }


     double out(double low ,double high){
        double final = (low +high)/2;
        return final;

    }

     int where(double d){
        for(int c:insert_order){
            double a = stats[c].low;
            double b = stats[c].high;
            if(a<d && d<=b){
                return c;


            }
        }
        return -1; //num not found return -1

    }

    double encode(string file_path){
        double scale = 1.0;
         ifstream myfile(file_path,ios::in| ios::binary);
        bool first=false;
        int ch;
        unordered_map<int,seq> begin;
        double base =1;

 
        double delta;
        double high;
        double low;
        int pw =1;
   

        while((ch =myfile.get())!=EOF){
            if(first==false){
                first=true;
                auto  begin =stats[ch];
                delta = begin.delta;
                high =begin.high;
                low =begin.low;
                continue;
              
                
            }
 
       
           
        
            vector<seq> pay =rng(low,high,delta);
            for(auto j:pay){
                if(j.num ==ch){
                    delta =j.delta;
                    high =j.high;
                    low = j.low;

                   
                    break;

                }

            }

            

          
        }
        myfile.close();


        cout<<"low:"<<low<<" high:"<<high<<endl;
        return out(low,high);




        }





};


int main(int argc, char* argv[]) {
    if (argc != 2) {
        cout << "Usage: " << argv[0] << " <file_path>" << endl;
        return 1;
    }

    string file_path = argv[1];

    compress comp;
    comp.build(file_path);
    comp.create();

    double encoded = comp.encode(file_path);

    cout << "encoded value: " << encoded << endl;

    return 0;
}