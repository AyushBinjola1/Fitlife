#ifndef FITLIFE_H
#define FITLIFE_H

#include <string>
#include <vector>

struct NutritionSummary {
    double calories, protein, carbohydrates, fats;
    NutritionSummary(double c = 0, double p = 0, double carbs = 0, double f = 0);
    NutritionSummary operator+(const NutritionSummary& other) const;
};

class Record {
protected:
    std::string date;
public:
    Record(const std::string& recordDate = "");
    virtual void display() const = 0;
    virtual ~Record();
    std::string getDate() const;
};

class Exercise {
private:
    std::string name, muscleGroup;
    int sets, repetitions;
    double weight, duration;
public:
    Exercise();
    Exercise(const std::string& exerciseName, const std::string& group, int exerciseSets,
             int exerciseRepetitions, double exerciseWeight, double exerciseDuration);
    std::string getName() const; std::string getMuscleGroup() const;
    int getSets() const; int getRepetitions() const;
    double getWeight() const; double getDuration() const;
    void display() const;
};

class Workout : public Record {
private:
    int workoutId;
    std::string workoutName;
    std::vector<Exercise> exercises;
public:
    Workout(int id = 0, const std::string& name = "Workout", const std::string& recordDate = "");
    int getId() const; std::string getName() const;
    const std::vector<Exercise>& getExercises() const;
    void addExercise(const Exercise& exercise);
    void addExercise(const std::string& name, const std::string& group, int sets, int reps, double weight, double duration);
    void editExercise(int index, const Exercise& exercise);
    void deleteExercise(int index);
    int calculateTotalSets() const; int calculateTotalRepetitions() const;
    double calculateTotalDuration() const;
    void display() const;
};

class Food {
private:
    std::string name;
    double quantity, caloriesPer100, proteinPer100, carbsPer100, fatsPer100;
public:
    Food(const std::string& foodName = "", double serving = 100, double calories = 0,
         double protein = 0, double carbohydrates = 0, double fats = 0);
    std::string getName() const; double getQuantity() const;
    double calculateCalories() const; double calculateProtein() const;
    double calculateCarbohydrates() const; double calculateFats() const;
};

struct FoodEntry {
    int id; std::string date, meal; Food food;
};

class Nutrition : public Record {
private:
    std::vector<FoodEntry> entries;
public:
    Nutrition(const std::string& recordDate = "");
    void addFood(const FoodEntry& entry); void editFood(int id, const FoodEntry& entry);
    void deleteFood(int id); const std::vector<FoodEntry>& getEntries() const;
    NutritionSummary calculateTotals(const std::string& selectedDate = "") const;
    void display() const;
};

class User {
private:
    std::string name, fitnessLevel, fitnessGoal;
    int age; double height, weight;
public:
    User(const std::string& userName = "Fitness Explorer", int userAge = 0, double userHeight = 0,
         double userWeight = 0, const std::string& level = "Beginner", const std::string& goal = "General Fitness");
    std::string getName() const; int getAge() const; double getHeight() const; double getWeight() const;
    std::string getFitnessLevel() const; std::string getFitnessGoal() const;
};

class FitnessTools {
public:
    static double calculateBMI(double weightKg, double heightCm);
    static std::string determineBMICategory(double bmi);
    static double waterProgress(double amount, double goal);
};

class FitLifeService {
private:
    std::string dataDirectory;
    std::vector<Workout> workouts;
    std::vector<FoodEntry> foodLog;
    User profile;
    int nextWorkoutId, nextFoodId;
    void ensureFiles();
public:
    FitLifeService(const std::string& directory = "data");
    void load();
    const std::vector<Workout>& getWorkouts() const; const std::vector<FoodEntry>& getFoodLog() const;
    std::vector<Food> getFoodDatabase() const;
    int saveWorkout(const std::string& name, const std::string& date, const std::vector<Exercise>& exercises);
    void deleteWorkout(int id);
    int saveFood(const std::string& date, const std::string& meal, const Food& food);
    void editFood(int id, const std::string& date, const std::string& meal, const Food& food);
    void deleteFood(int id);
    NutritionSummary getNutritionTotals(const std::string& date) const;
    User getProfile() const; void saveProfile(const User& user);
    double getWater(const std::string& date) const; double getWaterGoal() const;
    void addWater(const std::string& date, double amount); void setWaterGoal(double goal);
    void saveFiles() const;
};

std::string todayDate();
std::string cleanField(const std::string& value);

#endif
