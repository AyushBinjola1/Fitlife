#include "FitLife.h"
#include <iostream>
#include <limits>
#include <iomanip>
using namespace std;

static void clearInput(){cin.clear();cin.ignore(numeric_limits<streamsize>::max(),'\n');}

int main(){
    FitLifeService app("data"); int choice=0;
    cout<<"\nFITLIFE - Console OOP Demonstration\n";
    while(choice!=9){
        cout<<"\n1. Complete workout\n2. View workouts\n3. Add food\n4. View food log\n5. Nutrition totals\n6. BMI calculator\n7. View profile\n8. Runtime polymorphism demo\n9. Exit\nChoice: ";
        if(!(cin>>choice)){clearInput();cout<<"Please enter a number.\n";continue;} clearInput();
        try{
            if(choice==1){string workoutName,exerciseName,group;int sets,reps;double weight,duration;cout<<"Workout name: ";getline(cin,workoutName);cout<<"Exercise: ";getline(cin,exerciseName);cout<<"Muscle group: ";getline(cin,group);cout<<"Sets: ";cin>>sets;cout<<"Repetitions: ";cin>>reps;cout<<"Weight kg (0 for bodyweight): ";cin>>weight;cout<<"Duration minutes: ";cin>>duration;clearInput();vector<Exercise> list;list.push_back(Exercise(exerciseName,group,sets,reps,weight,duration));int id=app.saveWorkout(workoutName,todayDate(),list);cout<<"Saved workout #"<<id<<".\n";}
            else if(choice==2){const vector<Workout>& list=app.getWorkouts();if(list.empty())cout<<"No saved workouts yet.\n";for(size_t i=0;i<list.size();i++)list[i].display();}
            else if(choice==3){string name,meal;double quantity,calories,protein,carbs,fats;cout<<"Food name: ";getline(cin,name);cout<<"Meal (Breakfast/Lunch/Snacks/Dinner): ";getline(cin,meal);cout<<"Quantity in grams: ";cin>>quantity;cout<<"Per 100g - calories protein carbs fats: ";cin>>calories>>protein>>carbs>>fats;clearInput();int id=app.saveFood(todayDate(),meal,Food(name,quantity,calories,protein,carbs,fats));cout<<"Saved food entry #"<<id<<".\n";}
            else if(choice==4){const vector<FoodEntry>& list=app.getFoodLog();if(list.empty())cout<<"No food entries yet.\n";for(size_t i=0;i<list.size();i++)cout<<list[i].date<<" | "<<list[i].meal<<" | "<<list[i].food.getName()<<" | "<<list[i].food.calculateCalories()<<" kcal\n";}
            else if(choice==5){NutritionSummary t=app.getNutritionTotals(todayDate());cout<<fixed<<setprecision(1)<<"Today: "<<t.calories<<" kcal, "<<t.protein<<" g protein, "<<t.carbohydrates<<" g carbs, "<<t.fats<<" g fats\n";}
            else if(choice==6){double weight,height;cout<<"Weight (kg): ";cin>>weight;cout<<"Height (cm): ";cin>>height;clearInput();double bmi=FitnessTools::calculateBMI(weight,height);cout<<fixed<<setprecision(1)<<"BMI: "<<bmi<<" - "<<FitnessTools::determineBMICategory(bmi)<<"\nBMI is a screening tool, not a diagnosis.\n";}
            else if(choice==7){User u=app.getProfile();cout<<u.getName()<<", "<<u.getAge()<<" years, goal: "<<u.getFitnessGoal()<<"\n";}
            else if(choice==8){Workout workout(0,"Polymorphism Demo",todayDate());workout.addExercise("Squat","Legs",3,10,0,10);Nutrition nutrition(todayDate());Record* records[2]={&workout,&nutrition};cout<<"Record base-class pointers call overridden display functions:\n";for(int i=0;i<2;i++)records[i]->display();}
            else if(choice!=9)cout<<"Choose a number from 1 to 9.\n";
        }catch(const exception& error){cout<<"Error: "<<error.what()<<"\n";clearInput();}
    }
    cout<<"Data saved. Goodbye!\n"; return 0;
}
