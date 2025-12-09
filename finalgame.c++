#include<iostream>
#include <fstream>
#include <vector>
#include <unistd.h>
#include <string>
#include <conio.h> 
#include <chrono>
#include <stdlib.h> 
#include <algorithm>
#include<sstream>
#include<map>
using namespace std;

string playerpassword,playername,playerscore;
int player_id=0;
vector< map <string,string>> character = {
{{"name","|wizard"},{"description","this character increase countdown 2 secord  |"},{"live","1"},{"time","32"}},
{{"name","|angle"},{"description","this character +1 extra live\t\t    |"},{"live","2"},{"time","30"}}
};

class user_ckeak{
    protected:
        //function เช็คว่า username,password ถูกต้องไหม
        bool cheak_user(string username,string password){
            string line,word;
            ifstream file("user.txt");
            vector<string> ch;
            if (file.is_open())
            {
                while (getline(file, line))
                {
                    stringstream ss(line);
                    while (getline(ss, word, ',')) {
                    ch.push_back(word);
                    }
                    if (username==ch[0] && password==ch[1]){
                        playername=username;
                        playerpassword=password;
                        playerscore=ch[2];
                        return true;
                        }
                    ch.clear();
                    player_id++; 
                    }
                file.close();
            }   
            return false;
        }
       //function เช็คว่า username มีอยู่แล้วไหม
        bool cheak_user(string username){
            string line,word,ch;
            ifstream file("user.txt");
            if (file.is_open())
            {
                while (getline(file, line))
                {   
                    stringstream ss(line);
                    while (getline(ss, word, ',')) {
                    ch=word;
                    break;
                    }
                    if (username==ch)
                    {
                        return true;
                    }
                }
                file.close();
            }   
            return false;
        }
        //function เช็คว่า pasward มี  spacebar หรือไม่
        bool spacebar_check(string text){
            for(char c:text){
            if(c==32){
            return true;}
        }
            return false;
        }
        //function เช็คว่า password มีตัวอักษรป่าว
        bool alphabet_check(string text){
            for(char c:text){
                if((c>='A'&&c<='Z')||(c>='a'&&c<='z')){return false;}
            }
            return true;
        }
};

class usermanage :public user_ckeak{
    public:
        //function resigter
        void signup()
        {
            string username, password;
            ofstream file("user.txt", ios::app);
            bool password_legal=true;
            if (file.is_open())
            {
                cout << "\n" << endl;
                cout << "|---------------------------------------|" << endl;
                cout << "|                signup                 |" << endl;
                cout << "|---------------------------------------|" << endl;
                cout << "\tEnter username: ";
                getline(cin,username);
                cout<<"\npassword must equal or more than 8 latter"<<endl;
                cout<<"password must have charater at least 1 lat"<<endl;
                cout<<"spacebar is ilegal in password\n"<<endl;
                cout << "\tEnter password: ";
                getline(cin,password);
                if (password.length()<8){
                    password_legal=false;
                }
                if(cheak_user(username)){
                    cout<<"\t***This username already exit***\n"<<endl;
                    password_legal=false;
                }
                if(alphabet_check(password)){
                    password_legal=false;
                }
                if(spacebar_check(password)){
                    password_legal=false;
                }
                if(password_legal){
                file <<username + "," + password +",0\n";
                cout<<"\t***sign up success***"<<endl;
                file.close();
                }
                else{
                    cout<<"\t***sign up fail***"<<endl;
                }
            }
            else
            {
                cout << "\n\t***Unable file***" << endl;
            }
        }
        //function login
        bool login(){
            string username, password;
            cout << "\n" << endl;
            cout << "|---------------------------------------|" << endl;
            cout << "|                 login                 |" << endl;
            cout << "|---------------------------------------|" << endl;
            cout << "\tEnter username: ";
            getline(cin,username);
            cout << "\tEnter password: ";
            getline(cin,password);
            if (username.empty() || password.empty()){
                cout << "\n\t   ***Login failed***" << endl;
                return false;
            }
            if (cheak_user(username,password))
            {
                cout << "\n\t   ***Login success***" << endl;
                return true;
            }
            else
            {
                cout << "\n\t   ***Login failed***" << endl;
                return false;
            }
            }
        //function update score ของ user 
        bool update_user_score(float new_score) {
            ifstream filein("user.txt");
            string line,userd;
            vector<string> datauser;
            if (!filein) {
                cerr<<"Unable to open file!"<<endl;
                return false;
            }
            //cout<<stof(playerscore)<<endl;
            if (new_score<=stof(playerscore)){
                return false;
                }
            while (getline(filein, line)) {
            datauser.push_back(line);
            }
            filein.close();
            datauser[player_id]=playername+","+playerpassword+","+to_string(new_score);
            ofstream fileout("user.txt");
            for (const string& updated_line : datauser) {
                fileout << updated_line << endl;
            }
            fileout.close();
            return true;
}
};

class game{
    private:
        //function เล่นเกมส์ 1 ตา
        float cheak_acurate(string memory,string text){
            int sor=0;
            for (int i=0;i<text.length();i++){
                if (memory[i]==text[i]){
                    sor++;}
            }
            float accurate=float(sor)/text.length()*100;
            cout<<"\t\t\t\taccurate = "<<float(sor)/text.length()*100<<endl;
            return accurate;
        }
        //function ใช้ตอน tabหยุดเล่น กับ ลบตัวอักษร
        void reset(string memory,string text,vector<string> color){
            system("cls");
            cout<<text<<endl<<endl;
            for(int i=0;i<memory.length();i++){
                if(memory[i]==text[i]){
                    cout<<color[1]+memory[i]+color[0];
                }
                else{cout<<color[2]+memory[i]+color[0];}
            }
        }
        //function เช็คว่า input เป็น uint ป่าว
        bool is_uint(const string& text);
    public:
        //function เล่นเกมส์พิมพ์ 
        float typing_game(string text, int time, float level) {
            system("cls");
            char in,out;
            string memory="";
            vector<string>color={"\033[0m", "\x1B[32m", "\x1B[31m", "\033[100;30m"};
            int Enter=13,backspace=8,tab=9;
            cout<<" ____________________________________"<<endl;    
            cout<<"|         You have"<<time<<"seconds"<<"          |"<<endl;
            cout<<"|____________________________________|"<<endl;
            sleep(1);
            cout <<"             _____  _____" <<endl;
            cout <<"           / ____|/  __  \\ "<<endl; 
            cout <<"          | |  ___| |  | |"<<endl;
            cout <<"          | | |__ | |  | |"<<endl;
            cout <<"          | |___| | |__| |"<<endl; 
            cout <<"           \\_____| \\____/"<<endl; 
            sleep(1);
            system("cls");
            cout<<text<<endl<<endl;;
            auto stop_time=chrono::steady_clock::now() + chrono::seconds(time);
            while(chrono::steady_clock::now()<stop_time) {
                    in=getch();
                    if(in==Enter) {
                        if(memory.length()==text.length()){
                            system("cls");
                            float acurate=cheak_acurate(memory,text);
                            if ( acurate>= 95.0){
                            float score=acurate*level;
                            return score;
                            }
                            else{return 0;}
                        }
                    } 
                    if(in==tab){
                        system("cls");
                        cout<<"press any key to go on!"<<endl;
                        auto tab_start=chrono::steady_clock::now();
                        out=getch();
                        system("cls");
                        reset(memory,text,color);
                        auto tab_time=chrono::steady_clock::now()-tab_start;
                        stop_time+=tab_time;
                    }
                    if(in>=32&&in<=126) {
                        if(memory.length()<text.length()){
                            memory+=in;
                            if(memory[memory.length() - 1]==text[memory.length() - 1]){
                                cout<<color[1]+in+color[0];
                            } 
                            else{
                                cout<<color[2]+in+color[0];
                            }
                        }
                    }
                    if (in==backspace&&!memory.empty()){
                        system("cls");
                        memory.pop_back();
                        reset(memory, text, color);
                    }
            }
            return 0;
        }
        //function แสดง ตัวละครที่มีทั้งหมด และ ให้ player เลือกตัวละคร
        int choose_charecter();
        //function สุ่มคำใน file words.txt มา 10 คำ
        string gettext();
};

bool game::is_uint(const string& text) {
    for (char c:text) {
        if (!(c>='0' && c<='9')) {
            return false;
        }
    }
    return true;
    }
int game::choose_charecter(){
            string choose;
            int choose_int;
            cout<<"_____________________________________________________"<<endl;
            cout<<"|                                                   |"<<endl;
            cout<<"|              choose your character!               |"<<endl;
            cout<<"|---------------------------------------------------|"<<endl;
            for(int i=0;i<character.size();i++){
                cout<<"|               press "<<i+1<<" for choose                  |"<<endl;
                cout<<character[i]["name"]<<" "<<character[i]["description"]<<"\n|___________________________________________________|"<<endl;
            }
            while (true){
               // cout << "*****************************************************\n";
                cout <<"                select agent: ";
                cin >> choose;
                if (is_uint(choose)){
                choose_int =stoi(choose);
                if(choose_int>0 && choose_int<=character.size()){
                    break;
                }}
                cout<<"           ***invalid choose input?***"<<endl;
                cin.clear();
            }
            return choose_int;
    }
string game::gettext(){
     vector<int>number;
            string line, text="";
            int c=1,l=0;
            srand(static_cast<unsigned int>(std::time(nullptr)));
            for (int i=1;i<=10;i++){
                number.push_back(rand()%1000+1);
            }
            sort(number.begin(),number.end());
            ifstream file("words.txt");
            if (file.is_open()){
            while(getline(file,line)){
                if(c==number[l]){
                        text=text+" "+line;
                        l++;
                    }
                    else{c++;}
                }
            }
            file.close();
            text.erase(text.begin());
            return text;
}

class adventrue:public game{
    public:
        string name;
        int live,time;
        adventrue(int live_player,int start_time){
            name="player";
            live=live_player;
            time=start_time;
        }
        
        adventrue(string playname,int live_player,int start_time){
            name=playname;
            live=live_player;
            time=start_time;

        }
        //function เล่นเกมส์ จนกว่าจะแพ้
        float  start_adventure(){
            char c ;
            float sum_score=0,score=0,level=1;
            system("cls");

            while(live>0){
                score=typing_game(gettext(),time,level);
                if(score>0){
                    sum_score+=score;
                    time--;
                    level+=0.2;
                    cout<<"\t\t\t\tyour now score is "<<sum_score<<" point"<<endl;
                    cout<<"\t\t\t\tpress any key to go on!";
                    c=getch();
                }
                else{
                    live--;
                }
                system("cls");
            }
            
            return sum_score;
        }
};

int main(int argc, char const *argv[]){
    bool userlogin=false;
    string choice;
    float sum_score;
    system("cls");
    usermanage user;
     while (true){
        cout << "|---------------------------------------|" << endl;
        cout << "|\t      welcome to my home    \t|" << endl;
        cout << "|---------------------------------------|" << endl;
        cout << "|\t1. sign up                  \t|" << endl;
        cout << "|\t2. play with login          \t|"<< endl;
        cout << "|\t3. play with no login       \t|" << endl;
        cout << "\tselect choice :";
        getline(cin,choice);
        if (choice == "1"){
            user.signup();
        }
        else if(choice== "2"){

            if(user.login()){
                userlogin=true;
                break;
            }
        }
        else if (choice == "3"){
            break;
        }
    }
    game g;
    sleep(1);
    system("cls");
        if(userlogin){
            cout<<"_____________________________________________________"<<endl;
            cout<<"|         welcome "<<playername<<" to type game!          |"<<endl;
            cout<<"|___________________________________________________|"<<endl;
        }
        else{
            cout<<"\t\twelcome player to type game!"<<endl;;
        }

        int charint=g.choose_charecter()-1;

        if(userlogin){
            adventrue ad(playername,stoi(character[charint]["live"]),stoi(character[charint]["time"]));
            sum_score=ad.start_adventure();
            cout<<"_____________________________________________________"<<endl;
            cout<<"|                                                   |"<<endl;
            cout<<"|                     game over                     |"<<endl;
            cout<<"|___________________________________________________|"<<endl;
            if(user.update_user_score(sum_score)){
                cout<<"congratulation '"<<ad.name<<"' high score!! "<<sum_score<<" point\n"<<endl;
            }
            else{
                cout<<"***well play '"<<ad.name<<"' your score is " <<sum_score<<" point***\n"<<endl;}
            //cout << "Username:"+playername+","+"Password:"+playerpassword+","+"score"+to_string(sum_score);
        }
        else{
            cout<<"play"<<endl;
            adventrue ad(stoi(character[charint]["live"]),stoi(character[charint]["time"]));
            sum_score=ad.start_adventure();
            cout<<"_____________________________________________________"<<endl;
            cout<<"|                                                   |"<<endl;
            cout<<"|                     game over                     |"<<endl;
            cout<<"|___________________________________________________|"<<endl;
            cout<<"\n   ****well play player "<<"your score is " <<sum_score<<" point****\n"<<endl;
            cout<<"___________________________________________________"<<endl;
        }
    return 0;
}