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
while(permiss != 'n' && permiss != 'N' && permiss != 'Y' && permiss != 'y' || (cin.peek() != '\n' && cin.peek() != EOF)){
    //no need for cin.fail - cin.clear, since char be any symbol so we won't need to wake up the cin
    cin.ignore(numeric_limits<streamsize>::max(),'\n');
cerr<<"Please, enter a valid answer: Y (yes) or N (no)"<<endl;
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
    while( (cin.peek() != '\n' && cin.peek() != EOF) || cin.fail()) {
cerr<<"[Value of not corresponding data type]"<<endl;
cin.clear();
cin.ignore(numeric_limits<streamsize>::max(),'\n');
cin>>data;} 
return data;
} //} cannot be there, since overwise we will return this value constantly


int checkuserinput (int check){ 
while ((cin.peek() != '\n' && cin.peek() != EOF) || (check <= 0 || cin.fail())){
    //by using the peek function we can check the next value since it will return the symbol that syn couldn't read, 
    //because of that checking if the charact that the cin could read isn't end of line or EOF, which means the user's input 
    //contained junk after the decimals, which were saved in the inputting buffer, subsequently the another cin,
    //which has to extact the first faced values of another data type like STRING OR CHAR (something that can contain g) 
    //as a consequnce it will be automatically readed by that cin, and the user won't even be able to insert its own value
cerr<<"[The inputed amount is invalid]"<<endl;
cin.clear();
cin.ignore(numeric_limits<streamsize>::max(),'\n');
cin>>check;}
return check;
}



int checkscore (int cscore, int maxlimit){
while ((cin.peek() != '\n' && cin.peek() != EOF) || cscore>maxlimit || cscore < 0 || cin.fail()){
try{
throw runtime_error ("Invalid score, more than limit or its data type is invalid");}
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
cin>>employecount; //if user insert
employecount = checkuserinput(employecount);
vector<int> emplscore (employecount);


for(int i=0; i<emplscore.size(); i++) {
cout<<"Input the score for - "<<i+1<<" employee: ";
cin>>score;

score = checkscore(score, maxlimit);
emplscore.at(i) = score; }
 
//1)provide all the operations with alredy existing scores
int Vmax, Vmin;
vector<int> sortedscores = emplscore; //vector to store sorted order

sort (sortedscores.begin(), sortedscores.end(), greater{}); //DO NOT SORT THE ORIGINAL VECTOR

change (emplscore, &Vmax, &Vmin);
atoplist(emplscore);
checkforLOG(); //it doesn't influence to the op, but it would be better if the log results would be uptaded as well 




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
cout<< "This score belongs to the --" << it - emplscore.begin() + 1<<"-- user"<<endl; 
} 
else {
cerr<<"No value encountered"<< endl;}
 
  cout<<"Do you want to look for another value (write y/n)? "<<endl;
 cin>>continueornot;
 continueornot = checksyn(continueornot); 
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
cout<<"What eployee do you want to access? "<<endl;
int em; cin>>em;

while ((cin.peek() != '\n' && cin.peek() != EOF) || (em <= 0 || cin.fail()) || em <= 0 || em>emplscore.size()){
 cerr<<"[The employee number is invalid. Please enter a valid employee number]" <<endl;
 cerr<<"[There are: "<<emplscore.size()<<" employees in the system.]"<<endl;
cin.clear();
cin.ignore(numeric_limits<streamsize>::max(),'\n');
cin>>em;}

cout<<"You accessed the "<< em <<" employee "<<"it's score is -- "<<emplscore[em-1]<<" --"<<endl;


//---(here make the system where you can add delete change the score)


 cout<<"What new score do you want to input?"<<endl;
int newscore; cin>>newscore;
newscore = checkscore(newscore, maxlimit);
emplscore[em-1] = newscore;





//---the uptade of all operations previously implemented 
cerr<<endl;
cerr<<"[The new changes were applied -> uptaded results in files]"<<emdl;
change(emplscore, &Vmax, &Vmin); //called the funct with uptaded el
atoplist(emplscore); //it will have the uptaded el? yes since we changed the value of one el from the vector
checkforLOG(); //it doesn't influence to the op, but it would be better if the log results would be uptaded as well 

cout<<"Do you want to change more values as well? (y/n)"<< endl; 
cin>>permiss; permiss = checksyn(permiss); //if it =y - continue, overwise - stop
} while (permiss != 'n'); }


 return 0;
}



/*
int employeeID = 101;
string employeeName = "Alex";
double employeeSalary = 2500.50;
int employeeAge = 25;


suppose we have 400 of these employees -> structure allows us to group variables of different dt in one
structure since owervise we would need to manage 400 separate variables

EXAMPLE OF NAMED STRUCTURE: is then we create a name of struct which can be used whenever we want
to create a variable of this type 
-------------------------------------------

stuct employees {
int age;
string name;
};   WE CREATED A DATA TYPE, not an employee yet, we described what each employee should contain 


int describes how an integer looks like
string describes how a string variable should look like but int his case
this data type describes how an employee should look like


int main(){
employees Employer 1;         //created an object of this data type, through which we will assign 
values to structure's members

Employer1.name = "anton";       the dot it the OPERATOR TO ACCESS A MEMMBER (memmber access operator)


}

--------------------------------------------
example:

employees student 1;
employees student 2; 
and how to make the program automatically create the necessary amount of objects and then the user can
select (or evaluate each employee or just enter its role or if you are administrator you can add or 
delete or change someone's score and NOT SCORE ONLY, but the employee as well)

student 1 and student 2 they act like 2 independent objects since despite they use the same structure's 
members, the user access to each of them separately by using their object's names
-----------------------------------------




Unnamed type of structures


struct { 
int 
string
} mystructure;


we hadn't created the name for this data type, instead we just created a variable 
Like type of structure doesn't have a reusable name, as a consequence we cannot use that type simply
explain the main function of the unnamed type structure (like why we cannot create more variables
of these types if they were no created initially when we were declaring the struct, BECAUSE OF THAT
WE CANNOT CREATE NEW VARIABLES IN THE OTHER FUNCTION, since this structure's name isn't reusable)

EWAYS TO DECLARE THE OBJECT OF THE NAMED STRUCTURE TYPE:
1)
struct employes{
int 
string
}  student1;              //by using this way we declared a data type for the named structure type 
                         //because of that its name is reusable, and we can create whenever we want the 
                        //amount of variables we want


2) 
struct employes{
int
string
};                         

employes Employer1;
employes Employer2;
//they are created out of any function, subsq can be used in any function 



3) Then we create in the main varibales of this data type (the data type is a nammed structure)

struct employes{
int
string}
int main(){
employes EMPLOYER1;
employes EMPLOYER2;}
 

LIKE THE VERIABLES CREATED IN A CERTAIN FUNCTION THEY ARE LOCAL TO IT
-----------------------------------
ONE STRUCTURE IN MULTIPLE VARIABLES

One structure can be used for multiple variables where each variable is independent to another despite 
they use the same acess members like 

struct employers{
int id;
string name;
double salary;
int score;
}

int main();
employers employer1; //created an object whith which we can access to a certain structure's memmber
employers employer2; 
employers employer3;

employer1.name="Harry";
employer2.name = "Germiona";
employer3.name = "Ron";

employer1.id = 3;
employer2.id = 15;
employer3.id = 1;


like in this case by declaring independently the objects we can assign to each structure's member 
their own iformation (EACH OBJECT STORES ITS OWN INFORMATION)

there is another way to declare the information for each object


employers employee1 = {3, "Harry", 45.2, 67 } //The declared inf inside the brackets has to be in the same
//order as it was declared inside the structure 
employers employee2 = {6, "Germiona", 34.2, 100}
                        this order cannot be mixed

                        THE VALUES ARE ASSIGNED ACCORDING TO THE ORDER IN TWHICH THEY WERE DECLARED



IN THE MODERN VERSION THERE IS ANOTHER WAY HOW WE CAN ASSSIGN INFORMATION BY USING THE OBJECTS

Employeers employee1 = {
.id =23;
.name = "Harry",
.salary = 25.00
.score = 45 };











*/