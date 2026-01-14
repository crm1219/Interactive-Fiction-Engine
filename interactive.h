// Interactive.h - header file outlining classes used in this program

#ifndef INTERACTIVE_H
#define INTERACTIVE_H

#include <iostream>
#include <vector>
#include <memory>
using namespace std;

class Option {
std::string text_;
std::string label_;
public:
    Option();
    Option(std::string text, std::string label);
    std::string getText() const;
    std::string getLabel() const;
    void setText(std::string new_text);
    void setLabel(std::string new_label);
};

class Choice {
std::size_t num_options_;
std::string label_;
std::vector<Option> options_;
public:
    Choice();
    Choice(std::size_t num_options, std::vector<Option> options, std::string label);
    size_t getNumOptions() const;
    void addOption(std::string newLabel, std::string newText);
    void removeOption(size_t index);
    Option at(size_t i);
    friend ostream& operator<<(ostream& out, const Choice& choice);
};

class StoryText {
std::string text_;
std::string choice_label_;
public:
    StoryText();
    StoryText(std::string text, std::string choice_label);
    friend ostream& operator<<(ostream& out, const StoryText& text);
    void setText(std::string new_text);
    std::string getChoice() const;
};

class SceneItem {
std::string name_;
int score_;
public: 
    SceneItem();
    SceneItem(std::string name);
    int getScore() const;
    void changeScore(int change);
};


#endif