#include "FitLife.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <stdexcept>
#include <ctime>
#include <direct.h>

using namespace std;

static vector<string> split(const string& line, char delimiter) {
    vector<string> parts; string item; stringstream stream(line);
    while (getline(stream, item, delimiter)) parts.push_back(item);
    return parts;
}

string cleanField(const string& value) {
    if (value.empty()) throw invalid_argument("A required text field is empty.");
    if (value.find('|') != string::npos || value.find('\n') != string::npos) throw invalid_argument("The | character and line breaks are not allowed.");
    return value;
}

string todayDate() {
    time_t now = time(0); tm* local = localtime(&now); char result[11];
    strftime(result, sizeof(result), "%Y-%m-%d", local); return result;
}

NutritionSummary::NutritionSummary(double c, double p, double carbs, double f) : calories(c), protein(p), carbohydrates(carbs), fats(f) {}
NutritionSummary NutritionSummary::operator+(const NutritionSummary& o) const { return NutritionSummary(calories+o.calories, protein+o.protein, carbohydrates+o.carbohydrates, fats+o.fats); }
Record::Record(const string& d) : date(d.empty() ? todayDate() : d) {}
Record::~Record() {}
string Record::getDate() const { return date; }

Exercise::Exercise() : sets(1), repetitions(1), weight(0), duration(1) {}
Exercise::Exercise(const string& n, const string& g, int s, int r, double w, double d) : name(cleanField(n)), muscleGroup(cleanField(g)), sets(s), repetitions(r), weight(w), duration(d) {
    if (s <= 0 || r <= 0 || w < 0 || d <= 0) throw invalid_argument("Exercise values must be positive; weight may be zero.");
}
string Exercise::getName() const{return name;} string Exercise::getMuscleGroup() const{return muscleGroup;}
int Exercise::getSets() const{return sets;} int Exercise::getRepetitions() const{return repetitions;}
double Exercise::getWeight() const{return weight;} double Exercise::getDuration() const{return duration;}
void Exercise::display() const { cout << name << " (" << muscleGroup << "): " << sets << " x " << repetitions << ", " << weight << " kg, " << duration << " min\n"; }

Workout::Workout(int id, const string& n, const string& d) : Record(d), workoutId(id), workoutName(n.empty()?"Workout":n) {}
int Workout::getId() const{return workoutId;} string Workout::getName() const{return workoutName;}
const vector<Exercise>& Workout::getExercises() const{return exercises;}
void Workout::addExercise(const Exercise& e){exercises.push_back(e);} void Workout::addExercise(const string& n,const string& g,int s,int r,double w,double d){addExercise(Exercise(n,g,s,r,w,d));}
void Workout::editExercise(int i,const Exercise& e){if(i<0||i>=(int)exercises.size())throw out_of_range("Exercise not found."); exercises[i]=e;}
void Workout::deleteExercise(int i){if(i<0||i>=(int)exercises.size())throw out_of_range("Exercise not found."); exercises.erase(exercises.begin()+i);}
int Workout::calculateTotalSets() const{int total=0;for(size_t i=0;i<exercises.size();i++)total+=exercises[i].getSets();return total;}
int Workout::calculateTotalRepetitions() const{int total=0;for(size_t i=0;i<exercises.size();i++)total+=exercises[i].getSets()*exercises[i].getRepetitions();return total;}
double Workout::calculateTotalDuration() const{double total=0;for(size_t i=0;i<exercises.size();i++)total+=exercises[i].getDuration();return total;}
void Workout::display() const{cout<<"Workout #"<<workoutId<<" - "<<workoutName<<" ("<<date<<")\n";for(size_t i=0;i<exercises.size();i++)exercises[i].display();}

Food::Food(const string& n,double q,double c,double p,double carbs,double f):name(n),quantity(q),caloriesPer100(c),proteinPer100(p),carbsPer100(carbs),fatsPer100(f){if(q<=0||c<0||p<0||carbs<0||f<0)throw invalid_argument("Food quantity must be positive and nutrients cannot be negative.");}
string Food::getName() const{return name;} double Food::getQuantity() const{return quantity;}
double Food::calculateCalories() const{return caloriesPer100*quantity/100;} double Food::calculateProtein() const{return proteinPer100*quantity/100;}
double Food::calculateCarbohydrates() const{return carbsPer100*quantity/100;} double Food::calculateFats() const{return fatsPer100*quantity/100;}
Nutrition::Nutrition(const string& d):Record(d){} void Nutrition::addFood(const FoodEntry& e){entries.push_back(e);}
void Nutrition::editFood(int id,const FoodEntry& e){for(size_t i=0;i<entries.size();i++)if(entries[i].id==id){entries[i]=e;return;}throw out_of_range("Food entry not found.");}
void Nutrition::deleteFood(int id){for(size_t i=0;i<entries.size();i++)if(entries[i].id==id){entries.erase(entries.begin()+i);return;}throw out_of_range("Food entry not found.");}
const vector<FoodEntry>& Nutrition::getEntries() const{return entries;}
NutritionSummary Nutrition::calculateTotals(const string& d) const{NutritionSummary t;for(size_t i=0;i<entries.size();i++)if(d.empty()||entries[i].date==d)t=t+NutritionSummary(entries[i].food.calculateCalories(),entries[i].food.calculateProtein(),entries[i].food.calculateCarbohydrates(),entries[i].food.calculateFats());return t;}
void Nutrition::display() const{cout<<"Nutrition log\n";for(size_t i=0;i<entries.size();i++)cout<<entries[i].food.getName()<<" - "<<entries[i].food.calculateCalories()<<" kcal\n";}

User::User(const string& n,int a,double h,double w,const string& l,const string& g):name(n),fitnessLevel(l),fitnessGoal(g),age(a),height(h),weight(w){if(a<0||h<0||w<0)throw invalid_argument("Profile numbers cannot be negative.");}
string User::getName()const{return name;}int User::getAge()const{return age;}double User::getHeight()const{return height;}double User::getWeight()const{return weight;}string User::getFitnessLevel()const{return fitnessLevel;}string User::getFitnessGoal()const{return fitnessGoal;}
double FitnessTools::calculateBMI(double w,double h){if(w<=0||h<=0)throw invalid_argument("Weight and height must be positive.");double m=h/100;return w/(m*m);}
string FitnessTools::determineBMICategory(double b){if(b<18.5)return "Underweight";if(b<25)return "Healthy range";if(b<30)return "Overweight";return "Obesity range";}
double FitnessTools::waterProgress(double a,double g){if(a<0||g<=0)throw invalid_argument("Water values are invalid.");return a/g*100;}

FitLifeService::FitLifeService(const string& dir):dataDirectory(dir),nextWorkoutId(1),nextFoodId(1){_mkdir(dataDirectory.c_str());ensureFiles();load();}
void FitLifeService::ensureFiles(){const char* names[]={"workouts.txt","nutrition.txt","profile.txt","water.txt"};for(int i=0;i<4;i++){string p=dataDirectory+"/"+names[i];ifstream in(p.c_str());if(!in){ofstream out(p.c_str());}}}
void FitLifeService::load(){workouts.clear();foodLog.clear();string line;ifstream wi((dataDirectory+"/workouts.txt").c_str());
 while(getline(wi,line)){try{vector<string> p=split(line,'|');if(p.size()<4)continue;Workout w(atoi(p[0].c_str()),p[1],p[2]);vector<string> list=split(p[3],';');for(size_t i=0;i<list.size();i++){vector<string> e=split(list[i],',');if(e.size()==6)w.addExercise(e[0],e[1],atoi(e[2].c_str()),atoi(e[3].c_str()),atof(e[4].c_str()),atof(e[5].c_str()));}workouts.push_back(w);if(w.getId()>=nextWorkoutId)nextWorkoutId=w.getId()+1;}catch(...) {}}
 ifstream ni((dataDirectory+"/nutrition.txt").c_str());while(getline(ni,line)){try{vector<string> p=split(line,'|');if(p.size()!=9)continue;Food f(p[3],atof(p[4].c_str()),atof(p[5].c_str())*100/atof(p[4].c_str()),atof(p[6].c_str())*100/atof(p[4].c_str()),atof(p[7].c_str())*100/atof(p[4].c_str()),atof(p[8].c_str())*100/atof(p[4].c_str()));FoodEntry e={atoi(p[0].c_str()),p[1],p[2],f};foodLog.push_back(e);if(e.id>=nextFoodId)nextFoodId=e.id+1;}catch(...) {}}
 ifstream pi((dataDirectory+"/profile.txt").c_str());if(getline(pi,line)){vector<string> p=split(line,'|');if(p.size()==6)profile=User(p[0],atoi(p[1].c_str()),atof(p[2].c_str()),atof(p[3].c_str()),p[4],p[5]);}}
const vector<Workout>& FitLifeService::getWorkouts()const{return workouts;}const vector<FoodEntry>& FitLifeService::getFoodLog()const{return foodLog;}
vector<Food> FitLifeService::getFoodDatabase()const{vector<Food> f;const char* n[]={"Banana","Apple","Orange","Mango","Rice (cooked)","Roti","Dal (cooked)","Paneer","Milk","Curd","Oats","Poha (cooked)","Rajma (cooked)","Chana (cooked)","Potato (boiled)","Almonds","Peanuts","Bread","Tofu","Soy chunks (dry)","Egg","Chicken breast (cooked)","Fish (cooked)","Sweet potato","Spinach","Broccoli","Quinoa (cooked)","Brown rice (cooked)","Cucumber","Tomato"};double v[][4]={{89,1.1,22.8,.3},{52,.3,13.8,.2},{47,.9,11.8,.1},{60,.8,15,.4},{130,2.7,28.2,.3},{297,9.7,46.4,7.5},{116,9,20,.4},{265,18.3,1.2,20.8},{61,3.2,4.8,3.3},{61,3.5,4.7,3.3},{389,16.9,66.3,6.9},{130,2.6,24,3},{127,8.7,22.8,.5},{164,8.9,27.4,2.6},{87,1.9,20.1,.1},{579,21.2,21.6,49.9},{567,25.8,16.1,49.2},{265,9,49,3.2},{76,8,1.9,4.8},{345,52,33,1},{155,13,1.1,11},{165,31,0,3.6},{140,24,0,4},{86,1.6,20.1,.1},{23,2.9,3.6,.4},{35,2.4,7.2,.4},{120,4.4,21.3,1.9},{123,2.7,25.6,1},{15,.7,3.6,.1},{18,.9,3.9,.2}};for(int i=0;i<30;i++)f.push_back(Food(n[i],100,v[i][0],v[i][1],v[i][2],v[i][3]));return f;}
int FitLifeService::saveWorkout(const string& n,const string& d,const vector<Exercise>& e){if(e.empty())throw invalid_argument("Add at least one exercise.");Workout w(nextWorkoutId++,cleanField(n),d);for(size_t i=0;i<e.size();i++)w.addExercise(e[i]);workouts.push_back(w);saveFiles();return w.getId();}
void FitLifeService::deleteWorkout(int id){for(size_t i=0;i<workouts.size();i++)if(workouts[i].getId()==id){workouts.erase(workouts.begin()+i);saveFiles();return;}throw out_of_range("Workout not found.");}
int FitLifeService::saveFood(const string& d,const string& m,const Food& f){FoodEntry e={nextFoodId++,d,cleanField(m),f};foodLog.push_back(e);saveFiles();return e.id;}
void FitLifeService::editFood(int id,const string& d,const string& m,const Food& f){for(size_t i=0;i<foodLog.size();i++)if(foodLog[i].id==id){foodLog[i].date=d;foodLog[i].meal=m;foodLog[i].food=f;saveFiles();return;}throw out_of_range("Food entry not found.");}
void FitLifeService::deleteFood(int id){for(size_t i=0;i<foodLog.size();i++)if(foodLog[i].id==id){foodLog.erase(foodLog.begin()+i);saveFiles();return;}throw out_of_range("Food entry not found.");}
NutritionSummary FitLifeService::getNutritionTotals(const string& d)const{NutritionSummary t;for(size_t i=0;i<foodLog.size();i++)if(d.empty()||foodLog[i].date==d)t=t+NutritionSummary(foodLog[i].food.calculateCalories(),foodLog[i].food.calculateProtein(),foodLog[i].food.calculateCarbohydrates(),foodLog[i].food.calculateFats());return t;}
User FitLifeService::getProfile()const{return profile;}void FitLifeService::saveProfile(const User& u){profile=u;saveFiles();}
double FitLifeService::getWater(const string& d)const{ifstream in((dataDirectory+"/water.txt").c_str());string line;double total=0;while(getline(in,line)){vector<string>p=split(line,'|');if(p.size()==2&&p[0]==d)total+=atof(p[1].c_str());}return total;}
double FitLifeService::getWaterGoal()const{ifstream in((dataDirectory+"/water_goal.txt").c_str());double g=2000;if(in>>g&&g>0)return g;return 2000;}
void FitLifeService::addWater(const string& d,double a){if(a<=0)throw invalid_argument("Water amount must be positive.");ofstream out((dataDirectory+"/water.txt").c_str(),ios::app);out<<d<<"|"<<a<<"\n";}
void FitLifeService::setWaterGoal(double g){if(g<=0)throw invalid_argument("Water goal must be positive.");ofstream out((dataDirectory+"/water_goal.txt").c_str());out<<g;}
void FitLifeService::saveFiles()const{ofstream wo((dataDirectory+"/workouts.txt").c_str());for(size_t i=0;i<workouts.size();i++){wo<<workouts[i].getId()<<"|"<<workouts[i].getName()<<"|"<<workouts[i].getDate()<<"|";const vector<Exercise>& e=workouts[i].getExercises();for(size_t j=0;j<e.size();j++){if(j)wo<<";";wo<<e[j].getName()<<","<<e[j].getMuscleGroup()<<","<<e[j].getSets()<<","<<e[j].getRepetitions()<<","<<e[j].getWeight()<<","<<e[j].getDuration();}wo<<"\n";}
ofstream no((dataDirectory+"/nutrition.txt").c_str());for(size_t i=0;i<foodLog.size();i++){const FoodEntry&e=foodLog[i];no<<e.id<<"|"<<e.date<<"|"<<e.meal<<"|"<<e.food.getName()<<"|"<<e.food.getQuantity()<<"|"<<e.food.calculateCalories()<<"|"<<e.food.calculateProtein()<<"|"<<e.food.calculateCarbohydrates()<<"|"<<e.food.calculateFats()<<"\n";}
ofstream po((dataDirectory+"/profile.txt").c_str());po<<profile.getName()<<"|"<<profile.getAge()<<"|"<<profile.getHeight()<<"|"<<profile.getWeight()<<"|"<<profile.getFitnessLevel()<<"|"<<profile.getFitnessGoal()<<"\n";}
