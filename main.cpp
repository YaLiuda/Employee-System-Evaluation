#include <iostream>
#include <stdexcept>
#include <fstream>
#include <vector>
#include <cctype>
#include <limits>
#include <algorithm>
 //FIX THE INPUTING SYSTEMS 
using namespace std;




//pre-declared a function, it does exists down bellow
void checkforLOG();


//a function which checks for YES OR NO inputs 
char checksyn(char permiss){ 
while(permiss != 'n' || permiss != 'N' || permiss != 'Y'|| permiss != 'y'){
cerr<<"Please, enter a valid answer: N (no) or Y (yes)"<<endl;
cin>>permiss;
}
return char;
}








int checkdatatypes (int data){ //function made to CHEK THE DATA TYPE 
    while(cin.fail()){
cerr<<"INVALID DATA TYPE, INSERT NEW VALUE "<<endl;
cin.clear();
cin.ignore(numeric_limits<streamsize>::max(),'\n');
cin>>data;} 
return data;
} //} cannot be there, since overwise we will return this value constantly


int checkuserinput (int check){
while (check <1 || cin.fail()){
cerr<<"The inputed amount is invalid"<<endl;
cin.clear();
cin.ignore(numeric_limits<streamsize>::max(),'\n');
cin>>check;}
return check;
}



int checkscore (int cscore, int maxlimit){
while(cscore>maxlimit || cscore < 1 || cin.fail()){
try{
throw runtime_error ("The score is > than the limit of selected evaluating system");}
catch (const exception & e){
    cout<<e.what()<<endl; }
cin.clear();
cin.ignore(numeric_limits<streamsize>::max(),'\n');
cin>>cscore;}
//if the return is gonna be located innside the while loop
//the score is gonna be returned constantly even without checking 
return cscore;
}



void change (vector<int>& ptr , int size, int *max, int *min) {

/*int ptr if we assign an array to a function it has to contain [] or * like symbol of array. Since otherwise 
we say like "int ptr is a single variable" */
*max = ptr[0];
*min = ptr[0];

int emplScoreMore = 0;
auto sum = 0;
int average= 0;
for (int i =0; i < size; i++) {
if (*max < ptr[i]) { //we use [] since we continue accessing using the
 //index based system    

*max = ptr[i]; }
 if (*min > ptr[i]) { 
 *min = ptr[i]; }
 sum += ptr[i];}

average = sum /size; 


//HERE CALCULATING THE AVERAGE WE COULD WRITE TO A FILE ALL SCORE WHICH
//ARE >= AVERAGE, BY USING
for (int j = 0; j < size; j++) {
if (ptr[j] > average) {
emplScoreMore ++;
}

}
cout <<"--"<<"Maximum score: "<<"--"<<*max<<endl;
cout <<"--"<< "Minimum score: " <<"--"<<*min<<endl;
cout <<"--"<< "Average score: " <<"--"<<average<<endl;
cout <<"--"<< "Employes whose score is more than average" <<"-- "<<emplScoreMore;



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






void checkforLOG(){
ifstream checkingforlog("server.log");

if(checkingforlog.is_open()){
    string loginfo;
while(getline(checkingforlog, loginfo)){
size_t index= loginfo.find("INFO");  
if(index != string::npos){    /*
    Like in this case the readed lines from the file are gonna be assigned to the loginfo variable 
thereafter we are looking for the word wrotten in the () if it finds it will return a index position where the word in the sentence beggins 
however the program will continue executing in case if the index position isnt equal to no position like if the word actually EXIST IN THE STRING LINE CURRENTLY 
thus writing to a file sentence where the info keyword is we use the loginfo variable since if the index was faunded means what the variable currently holded the necessary line*/
/* its like being able to actually output the sentence where the word what we are looking for locates is by outputting
the entire line where it was founded and the presence of index position confirmed it*/   


ofstream allinfo ("infofromfile.txt", ios::app); ///СРУСЛЛЛЛЛЛЛЛЛЛCHECKKKK

        if(!allinfo.is_open()){
            cerr<<"[FILE FAILED TO OPEN]";
        return ;
        } else {
            allinfo << loginfo <<endl; //writing index it will output the
             allinfo.close();} 
        
    } }}}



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


string anwer;
cin>> anwer;

while(cin.fail() || (anwer != "a" && anwer != "A" && anwer != "b" 
&& anwer != "B")){
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(),'\n');
cout<<"Your inserted value is invalid. Please, input the new one A (a) /OR/ B (b).  "<<endl;
cin>>anwer; //now its of correct data type  
}

if(anwer=="A" || anwer=="a"){
maxlimit=10; 
}
else if(anwer=="B" || anwer=="b"){
maxlimit=100;}     



int score;
int employecount=0; 

cout<<" Enter, how many employees do you want to evaluate? ";
cin>>employecount;
employecount = checkuserinput(employecount);
vector<int> emplscore (employecount);

//int  = 0; 

for(int i=0; i<emplscore.size(); i++) {
cout<<"Input the score for: "<<i+1<<" employee.";

cin>>score;
//CREATE A SEPARATE FUNCTION WHERE I WILL CHECK THE SCORE
score = checkscore(score, maxlimit); 
//we still have to check if the score is >maxlimit
emplscore.at(i) = score; }
 



//creating a leaderboard made max of 3 score, independing if the 
//vector's size is less than 3 
sort (emplscore.begin(), emplscore.end(), greater{});
//by using the sort algorith i sorted all the elements fromt he greates to lowest



//----------------------------------------------------------------------------------------------
//created a 3 top list 
ofstream lead ("leaderboard.txt");
if (!lead.is_open()) {
    cerr << "--FAILED TO OPEN A FILE, TO INSERT THE LEADERBOARD RESULTS--";
    return 1;
} else { 
int counter =0; 
lead<<"The TOP 3 scores leaders:"<<endl;

for(int &x : emplscore){ 
counter++; 

lead<< counter << ". " << x <<endl;//used the counter to showcase the place like 1. 2. ...
if(counter==3){ 
    break;}}
lead.close();}
//created a 3 top list 
//-------------------------------------------------------------------------------------------------




//-----------------------------------------------------------------------------------------------
//VALUE FINDER
 //WE CANNOT USE BREAK, SINCE IT WILL LEAVE THE ENTIRE DO WHILE LOOP -> just ask after the if and else statements


cout<<"Do you want to search for a score? If yes, input 1. If no, input 0."<<endl;
int cont;
cin>>cont;
cont = checkdatatypes(cont); 
if(cont == 0){}  //we cannot compare a char cont to an integer 0 -> cont has to be int 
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



/*SECOND SCENARION 2. (WHILE LOOP)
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







int Vmax, Vmin;
//pass the scores to calculate



//and how to make all that happen with te call of 1 function?

cout<< "Do you want to change any score (y/n)? "<< endl;
char permiss;
cin>>permiss;
permiss = checksyn(permiss); //y n
if(permiss == 'n'){cout<<"you've choseen to not change scores"; break; //THIS BREAK WHAT WILL BREAK? 
}

else{ 
do{                 
//---
cout<<"What eployee do you want to access? "<<endl;
int em; cin>>em;
/*but if we will make separetely the check with the out of range -> the user can input value of incorect data type
as well*/
while(cin.fail() || emplscore.at(em)){
    try{ 
        throw runtime_error ("[invalid employee] The inserted employee doesn't exist, or the input itself is invalid.");}
         catch (exception & err){
        cout<<err.what()<<endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max,'\n');}
        cout<<"Insert another employee, you want to access "<<endl; 
        cin>>em;}
//---
 cout<<"What new score do you want to input?"<<endl;
 score call the function with the >1 || maxlimit 


         {}
em=newscore;






cout<<"Do you want to change more values as well? (y/n)"<< endl; 
cin>>permiss; permiss = checksyn(permiss); //if it =y - continue, overwise - stop
} while (permiss !=n);





-have to access any score at()
if we cahnge -> we call the score board function to uptade changes  +  repeatedly call the
change function (if we change value after operations)
-do you want to continue or not





//we have to make a while loop which will ask the user to continue imputting values
//    till one of them won't be equal to n or y  -> create a separate function for it + change the program bellow



//don't want to make any cheker with data type 

char change = 'y';


//create here the system where user cn change values 
// + if it does, call checkscore + the leaderboard function
 change (emplscore, emplscore.size(), &Vmax, &Vmin);
//we could repeat that action even after we have done these operations


 return 0;
}
/*what happens if the user want to input new score for a certain employee? the entire program has
to run from beggenning? at least the calculations */



/creation of checksyn function