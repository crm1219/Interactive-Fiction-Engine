// Interactive_lib.cpp - file that defines all the class functions used in this program

#include <iostream>
#include <string>
#include "interactive.h"
using namespace std;

// Option class functions

// Default constructor
Option::Option() {}

// Constructor
Option::Option(std::string text, std::string label)
{
    text_ = text;
    label_ = label;
}

// Text getter
std::string Option::getText() const
{
    return text_;
}

// Label getter
std::string Option::getLabel() const
{
    return label_;
}

// Text setter
void Option::setText(std::string new_text)
{
    text_ = new_text;
}

// Label setter
void Option::setLabel(std::string new_label)
{
    label_ = new_label;
}


// Choice class functions

// Default constructor
Choice::Choice()
{
    num_options_ = 0;
}

// Constructor
Choice::Choice(std::size_t num_options, std::vector<Option> options, std::string label) {
    num_options_ = num_options;
    label_ = label;
    for (size_t i = 0; i < num_options; i++)
    {
        options_.push_back(options[i]);
    }
}

// Num options getter
size_t Choice::getNumOptions() const
{
    return num_options_;
}

// Function to add a new option to a choice
void Choice::addOption(std::string newLabel, std::string newText)
{
    Option newOption(newText, newLabel);
    options_.push_back(newOption);
    num_options_ ++;
}

// Function to essentially remove a single option from the options vector - necessary since the erase method would have to be overloaded in order to work on a vector of option objects
void Choice::removeOption(size_t index)
{
    for (size_t i = index; i < (num_options_ - 1); i++)
    {
        options_[i].setLabel(options_[i+1].getLabel());
        options_[i].setText(options_[i+1].getText());
    }
    num_options_--;
}

// Function to access a particular option at an index within the options vector; throws std::out_of_range if index is invalid
Option Choice::at(size_t i)
{
    if (i < 0 || i >= num_options_) {
        throw std::out_of_range("Tried to access invalid index");
    }
    return options_[i];
}

// Overloaded output operator for choice class
ostream& operator<<(ostream& out, const Choice& choice)
{
    for (size_t i = 0; i < choice.num_options_; i++)
    {
        out << i + 1 << ". " << choice.options_[i].getText() << endl;
    }
    return out;
}

// StoryText class functions

// Default constructor
StoryText::StoryText()
{
    text_ = "";
    choice_label_ = "";
}

// Constructor
StoryText::StoryText(std::string text, std::string choice_label) 
{
    text_ = text;
    choice_label_ = choice_label;
};

// Overload output operator for story class
ostream& operator<<(ostream& out, const StoryText& text)
{
    out << text.text_ << endl;
    return out;
}

// Text setter
void StoryText::setText(std::string new_text)
{
    text_ = new_text;
}

// Choice label getter
std::string StoryText::getChoice() const
{
    return choice_label_;
}

// Scene item class functions

// Default constructor
SceneItem::SceneItem()
{
    score_ = 0;
}

// Constructor
SceneItem::SceneItem(std::string name)
{
    name_ = name;
    score_ = 0;
}

// Score getter
int SceneItem::getScore() const
{
    return score_;
}

// Score setter
void SceneItem::changeScore(int change)
{
    score_ += change;
}