#include <iostream>
#include <stdexcept>
#include <fstream>
#include <vector>
#include <cctype>
#include <limits>
#include <algorithm>
using namespace std;



//pre-declared a function, it does exists bellow
void checkforLOG();


//a function which checks for YES OR NO inputs 
char checksyn(char permiss){ 
while(permiss != 'n' && permiss != 'N' && permiss != 'Y' && permiss != 'y'){
cerr<<"Please, enter a valid answer: N (no) or Y (yes)"<<endl;
cin>>permiss;}

return permiss;
}



//created a 3 top list (just writes to a file)
void atoplist(vector<int>&emplscore){ //we have to pass the vector itself as a function parameter
ofstream lead ("leaderboard.txt");
if (!lead.is_open()) {
    cerr << "--FAILED TO OPEN A FILE, TO INSERT THE LEADERBOARD RESULTS--";
    return; //it cannot return anything
} else { 
int counter =0; 
lead<<"The TOP 3 scores leaders:"<<endl;

for(int &x : emplscore){ 
counter++; 

lead<< counter << ". " << x <<endl;//used the counter to showcase the place like 1. 2. ...
if(counter==3){ 
    break;}}
lead.close();}}






int checkdatatypes (int data){ //function made to CHEK THE DATA TYPE 
    while(cin.fail()){
cerr<<"[Value of not corresponding data type]"<<endl;
cin.clear();
cin.ignore(numeric_limits<streamsize>::max(),'\n');
cin>>data;} 
return data;
} //} cannot be there, since overwise we will return this value constantly


int checkuserinput (int check){
while (check <=1 || cin.fail()){
cerr<<"[The inputed amount is invalid]"<<endl;
cin.clear();
cin.ignore(numeric_limits<streamsize>::max(),'\n');
cin>>check;}
return check;
}



int checkscore (int cscore, int maxlimit){
while(cscore>maxlimit || cscore < 0 || cin.fail()){
try{
throw runtime_error ("The score is > than the limit of selected evaluating system");}
catch (const exception & e){
    cerr<<e.what()<<endl; }
cin.clear();
cin.ignore(numeric_limits<streamsize>::max(),'\n');
cin>>cscore;}
//if the return is gonna be located innside the while loop
//the score is gonna be returned constantly even without checking 
return cscore;
}



void change (vector<int>& ptr , int *max, int *min) {
*max = ptr[0];
*min = ptr[0];

int emplScoreMore = 0;
auto sum = 0;
int average= 0;
for (int i =0; i < ptr.size(); i++) {

if (*max < ptr[i]) {  
*max = ptr[i]; }

 if (*min > ptr[i]) { 
 *min = ptr[i]; }

 sum += ptr[i];}

average = sum /ptr.size(); 


//HERE CALCULATING THE AVERAGE WE COULD WRITE TO A FILE ALL SCORE WHICH
//ARE >= AVERAGE, BY USING
for (int j = 0; j < ptr.size(); j++) {
if (ptr[j] > average) {
emplScoreMore ++;
}}

cout<<endl;
cout<<"[calculation's results]"<<endl;
cout <<"--"<<"Maximum score: "<<"--"<<*max<<endl;
cout <<"--"<< "Minimum score: " <<"--"<<*min<<endl;
cout <<"--"<< "Average score: " <<"--"<<average<<endl;
cout <<"--"<< "Employes whose score is more than average: " <<"--"<<emplScoreMore<<endl;



ofstream tofile("tofile.txt");
if(!tofile.is_open()){
cerr<<"[The file named: tofile, failed to open, consequently failed to insert produce results]";
return;
} else { tofile<< "[Employees score results...]"<<endl;
tofile <<"--"<<"Maximum score: "<<"--"<<*max<<endl;
tofile <<"--"<< "Minimum score: " <<"--"<<*min<<endl;
tofile <<"--"<< "Average score: " <<"--"<<average<<endl;
tofile <<"--"<< "Employes whose score is more than average" <<"-- "<<emplScoreMore<<endl;
tofile.close(); }

checkforLOG();
}





//---------------------------------------------------------------------------------
    //CHECKING THE LOGS
void checkforLOG(){
ifstream logread ("server.log");
if (!logread.is_open()){
    cerr<<"[Failed to open the log file ]";
} else {
ofstream info ("infofromfile.txt", ios::trunc); 

string linesfromlog;
while(getline(logread, linesfromlog)){
size_t in = linesfromlog.find("INFO");
if(in != string::npos){

if(!info.is_open()){
cerr<<"[Failed to open the file to insert all info messages]"<<endl;
} else { info<<linesfromlog<<endl;}
} //no else for npos
} info.close();
  //when we alredy finish reading from the file, we will close the file
  logread.close();} //it has to be closed, if it was initially opened -> inside the else statement
   }

//--------------------------------------------------------------------------------------

int main() {
int maxlimit=10;
cout<<"Wich system evaluating you prefer to use?"<< endl;
cout<< "For 1-10 write A. For 1-100 write B"<< endl;
  
/*SCENARIO 1
(then the data type of a vaiable is char ---> no need for the cin fail function) 


char anser;
cin>>anwer;
while(anwer!='a' && anwer != 'A' && anwer != 'B' && anwer != 'b'){
try{ 
throw runtime_error ("User's input is invalid");}
catch (const & exception err){
cerr<<err.what()<<endl;
} cin>>anwer;} 


if(anwer=='A' || anwer=='a'){
maxlimit=10; 
}
else if(anwer=='B' || anwer=='b'){
maxlimit=100;}     

while(cin.fail() || (anwer != 'a' && anwer !='A' && anwer !='b' 
&& anwer !='B')){
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(),'\n');
cout<<"Your inserted value is invalid. Please, input the new one A (a) /OR/ B (b).  "<<endl;
cin>>anwer; //now its of correct data type  
}

if(anwer=='A' || anwer=='a'){
maxlimit=10; 
}
else if(anwer=='B' || anwer=='b'){
maxlimit=100;}     



//if i write here ||, subsequently if the one of them is gonna be or true || true OR true||false  -> 
//  TRUE WILL BE RETURNED, THE LOOP WILL CONTINUE RUNNING. BUT USING &&, IF ONE OF THEM IS TRUE, */

//SCENARIO 2. When anwer is of string data type 
string anwer;
cin>> anwer;

while(cin.fail() || (anwer != "a" && anwer != "A" && anwer != "b" && anwer != "B")){
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(),'\n');
cout<<"Your inserted value is invalid. Please, input the new one A/a OR B/b. "<<endl;
cin>>anwer;}


if(anwer=="A" || anwer=="a"){
maxlimit=10;}

else if(anwer=="B" || anwer=="b"){
maxlimit=100;}     



int score;
int employecount=0; 

cout<<"Enter, how many employees do you want to evaluate? ";
cin>>employecount;
employecount = checkuserinput(employecount);
vector<int> emplscore (employecount);


for(int i=0; i<emplscore.size(); i++) {
cout<<"Input the score for: "<<i+1<<" employee.";
cin>>score;

score = checkscore(score, maxlimit);
emplscore.at(i) = score; }
 
//1)provide all the operations with alredy existing scores
int Vmax, Vmin;
 change (emplscore, &Vmax, &Vmin);



sort (emplscore.begin(), emplscore.end(), greater{});
atoplist(emplscore); //---created a 3 top list, thanks to the sorted el inside the vector


//-----------------------------------------------------------------------------------------------
//VALUE FINDER
 //WE CANNOT USE BREAK, SINCE IT WILL LEAVE THE ENTIRE DO WHILE LOOP -> just ask after the if and else statements
cout<<endl;
cout<<"Do you want to search for a score? If yes, input 1. If no, input 0."<<endl;
int cont;
cin>>cont;
cont = checkdatatypes(cont); 
if(cont == 0){}  //we cannot compare a char cont to an integer 0 -> cont has to be int not char
 else if (cont == 1){
char continueornot = 'y'; //cannot be declared inside the DO BLOCK since overwise the WHILE condition cannot see it (an error will be raised - out of scope)

//FIRST SCENARIO 1. (DO-WHILE)
//why i prefered to use the do while loop since in this case it will look cleaner, and it
//simply fits better to that role, snce we are doing the same thing, while the condition is true (  {}WHILE ())
do{ 

 cout<<"What value are you looking for?"<<endl;
 int findscore;
 cin>>findscore;
 findscore = checkuserinput(findscore);
 auto it = find(emplscore.begin(), emplscore.end(), findscore);
 
  if (it != emplscore.end()){
cout<<"the value was successfully encountered -> "<< *it<< endl;
cout<< "This score belongs to the user with this index -> " << it - emplscore.begin()<<endl; 
} 
else {
cerr<<"No value encountered"<< endl;}
 
  cout<<"Do you want to look for another value (write y/n)? "<<endl;
 cin>>continueornot;
 //no need for a check for y or n, since the do while loop, WILL continue going only with y OR Y, n or c doesn't matter, it will stop
    } while (continueornot == 'y' || continueornot == 'Y'); 
 }



/*SECOND SCENARION 2. (WITH WHILE LOOP)
char continueornot2 = 'y';
while(contnueornot2== 'y' || continueornot2 == 'Y'){

 cout<<"What value are you looking for?"<<endl;
 int findscore;
 cin>>findscore;
 findscore = checkuserinput(findscore);
 auto it = find(emplscore.begin(), emplscore.end(), findscore);
 
  if (it != emplscore.end()){
cout<<"the value was successfully encountered -> "<< *it<< endl;
cout<< "This score belongs to the user with this index -> " << it - emplscore.begin()<<endl; 
} 
else {
cerr<<"No value encountered"<< endl; }
cout<<"Do you want to continue looking for another value (write y/n)"<<endl;
cin>>continueornot2; 

//if user input Y, the entire loop will start from the beggining, if another 
//value it will input, the loop will stop entirely -> stopped seaching for elements
}

*/
//-----------------------------------------------------------------------------------------------------------------





//and how to make all that happen with te call of 1 function?
//ALL THAT COULD BE A SEPARATE FUNCTION WHICH WILL RETURN THE VECTOR WITH UPTADED EL


cout<< "Do you want to change any score (y/n)? "<< endl;
char permiss;
cin>>permiss;
permiss = checksyn(permiss); //y n
if(permiss == 'n'){cout<<"you've choseen to not change scores"<<endl; //INSIDE THE IF STATEMENT BREAK ISNT' AVAIBLE
}//why not to place it inside the do block?? so the break will work

else{ 
do{                 
//---
------------------------------------------------------------------------------------------------
/*
try to reinvent that system but with the at function which has to be inside the try block. Since, overwise, throwing an error, the catch fails to catch it.

*/


cout<<"What eployee do you want to access? "<<endl;
int em; cin>>em;

while(cin.fail() || emplscore.at(em)) {
    try{ 
        throw runtime_error ("[invalid employee] The inserted employee doesn't exist, or the input itself is invalid.");}
         catch (exception & err){
        cout<<err.what()<<endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(),'\n');}
        cout<<"Insert another employee, you want to access "<<endl; 
        cin>>em;}
cout<<"You accessed the "<< em <<" employee "<<"it's score is -- "<<emplscore[em-1]<<" --"<<endl;
bool ch1 = true; bool ch2 = true;
while(ch1 == true && ch2 ==true){
    try{
     emplscore.at(em);
     catch (exception & err){
        cerr<<err.what()<<endl;
        cin>>em; //HOW TO MAKE THAT VALUE TO BE CHEKED, SINCE OVERWISE ch1 !=false 
        ch1=false;
if(cin.fail()){
throw runtime_error (....)
catch
cin>>...
=false                             
}

     }
    }
}



--------------------------------EXPERIMENTAL ZONE---------------------------------------------







cout<<"What eployee do you want to access? "<<endl;
int em; cin>>em;

while(cin.fail() || em<0 || em>emplscore.size()){
    try{ 
        throw runtime_error ("[invalid employee] The inserted employee doesn't exist, or the input itself is invalid.");}
         catch (exception & err){
        cout<<err.what()<<endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(),'\n');}
        cout<<"Insert another employee, you want to access "<<endl; 
        cin>>em;}
cout<<"You accessed the "<< em <<" employee "<<"it's score is -- "<<emplscore[em-1]<<" --"<<endl;



//---(here make the system where you can add delete change the score)
 cout<<"What new score do you want to input?"<<endl;
int newscore; cin>>newscore;
newscore = checkscore(newscore, maxlimit);
emplscore.at(em) = newscore; //we just access a certain el inside the vector (like to a certain employee) + we cahnge its value
//---the uptade of all operations previously implemented 
change(emplscore, &Vmax, &Vmin); //called the funct with uptaded el
atoplist(emplscore); //it will have the uptaded el? yes since we changed the value of one el from the vector


cout<<"Do you want to change more values as well? (y/n)"<< endl; 
cin>>permiss; permiss = checksyn(permiss); //if it =y - continue, overwise - stop
} while (permiss != 'n'); }


 return 0;
}
