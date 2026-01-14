// Interactive.cpp - file for running the main functionality of this program

#include <iostream>
#include <map>
#include "C:\swipl\include\SWI-cpp2.h"
#include "C:\swipl\include\SWI-cpp2.cpp"
#include "interactive.h"

using namespace std;

int main(int argc, char** argv) 
{
  // Prolog engine initialization
  PlEngine e(argv[0]);

  // Initialization of story components

  bool ending = false;
  bool validChoice;
  int choiceSelect = 0;

  // Scene item variables and map

  SceneItem aesyle("aesyle");
  SceneItem ferryman("ferryman");
  SceneItem river("river");

  std::map<std::string, SceneItem> sceneItemMap = {{"aesyle", aesyle}, {"ferryman", ferryman}, {"river", river}};

  // Story text variables and map

  StoryText intro("Setting: The banks of the river Styx, the first entry point into the Underworld and the first river you must cross. Violets bloom on its shores, and the ferryman waits by the edge of the water, a tall, grim man in dark robes.\nFerryman: Turn back.\nHis voice grates like bone scraping against bone.", "openingChoice");

  StoryText must("Ferryman: You must.", "goBackChoice");

  StoryText why("Ferryman: You breathe. Your hearts beats. You are not permitted here. Go.", "openingChoice");

  StoryText far("Ferryman: You've come too far. You will go no farther.", "goBackChoice");

  StoryText save("Ferryman: So many have someone to save. If I permitted everyone through who wished to bring someone back, it would be scarcely any time before this place emptied itself.", "saveChoice");

  StoryText guardian("Ferryman: Perhaps not. I am not the guarddog they keep chained at the bottom of that well - though I hardly see the use of them if they let you through. But I am the keeper of this river, and it is my place to decide who crosses and who stays upon the banks.", "stayChoice");

  StoryText pay("Ferryman: Payment means nothing. This place is not meant for the living to enter as they please.", "saveChoice");

  StoryText orpheus("Ferryman: Do not speak of that man to me.", "orpheusChoice");

  StoryText willing("Ferryman: Few. But it changes nothing. You will not cross.", "goBackChoice");

  StoryText deserve("Ferryman: Everyone believes that. They are always wrong.", "deserveChoice");

  StoryText power("Ferryman: No one gave me anything. The power is my own. This river runs with my blood, and it will drown you before you can cross.", "drownChoice");

  StoryText swim("Ferryman: Then you're willing to drown.", "drownChoice");

  StoryText whynot("Ferryman: He was a fool. A liar. A coward. Go back, unless you wish to meet the same fate as him.", "desperationChoice");

  StoryText same("Ferryman: No reason except for one. I will not permit it.", "stayChoice");

  StoryText different("Ferryman: They always are.", "desperationChoice");

  StoryText cantsay("Ferryman: It is only the truth.", "desperationChoice");

  StoryText believe("Ferryman: What I want is of no concern to anything. Nor is what you want. All these souls here, these shades - they do nothing but want, nothing but hunger, and it changes nothing, do you understand? They are consumed by their want. So even if you find him, he will not see you. He will not recognize you. Go back.", "desperationChoice");

  StoryText please("Ferryman: I know you believe that is so. But you cannot. This is no place for those who yet live.", "pityChoice");

  StoryText pity("Ferryman: Pity does not last in this place.", "pityChoice");

  StoryText cross("Ferryman: And you will drown.", "drownChoice");

  StoryText sobeit("", "ending");

  StoryText thedead("", "ending");

  std::map<string, StoryText> textMap = {{"intro", intro}, {"must", must}, {"why", why}, {"far", far}, {"save", save}, {"guardian", guardian}, {"pay", pay}, {"orpheus", orpheus}, {"willing", willing}, {"deserve", deserve}, {"power", power}, {"swim", swim}, {"whynot", whynot}, {"same", same}, {"different", different}, {"cantsay", cantsay}, {"believe", believe}, {"please", please}, {"pity", pity}, {"cross", cross}, {"sobeit", sobeit}, {"thedead", thedead}};

  // Choice variables and map

  Choice openingChoice(3, {Option("Aesyle: I can't.", "must"), Option("Aesyle: Why?", "why"), Option("Aesyle: But I've come this far.", "far")}, "openingChoice");
  
  Choice goBackChoice(3, {Option("Aesyle: There's someone here. Someone I have to save.", "save"), Option("Aesyle: You are not the guardian of this place. It is not your place to decide who enters.", "guardian"), Option("Aesyle: I can pay for my passage, if that's what you desire.", "pay")}, "goBackChoice");

  Choice saveChoice(3, {Option("Aesyle: But you permitted Orpheus through, did you not?", "orpheus"), Option("Aesyle: But how many make it this far? How many are willing to go this far?", "willing"), Option("Aesyle: But he shouldn't have died. He deserves to live.", "deserve")}, "saveChoice");

  Choice stayChoice(2, {Option("Aesyle: And what gives you that right? Who gave you that power?", "power"), Option("Aesyle: I'm willing to swim.", "swim")}, "stayChoice");
  
  Choice orpheusChoice(2, {Option("Aesyle: Why not?", "whynot"), Option("Aesyle: He made it to the bottom of this place. So there's no reason why I cannot do the same.", "same")}, "orpheusChoice");

  Choice deserveChoice(3, {Option("Aesyle: He's different.", "different"), Option("Aesyle: You can't say that.", "cantsay"), Option("Aesyle: Is that what you want to believe? That everyone who is here deserves to be here?", "believe")}, "deserveChoice");

  Choice desperationChoice(3, {Option("Aesyle: Have you no pity?", "pity"), Option("Aesyle: Please. I have to cross.", "please"), Option("Aesyle: All right. If you won't take me across, then I will cross on my own.", "cross")}, "desperationChoice");

  Choice pityChoice(1, {Option("Aesyle: All right. If you won't take me across, then I will cross on my own.", "cross")}, "pityChoice");

  Choice drownChoice(1, {Option("Aesyle: So be it.", "sobeit")}, "drownChoice");

  std::map<string, Choice> choiceMap = {{"openingChoice", openingChoice}, {"goBackChoice", goBackChoice}, {"stayChoice", stayChoice}, {"saveChoice", saveChoice}, {"orpheusChoice", orpheusChoice}, {"deserveChoice", deserveChoice}, {"desperationChoice", desperationChoice}, {"pityChoice", pityChoice}, {"drownChoice", drownChoice}};

  // Title to scene
  cout << "Violets" << endl;
  cout << "Note: Type in -1 to return to a previous choice at any time." << endl;

  // Starting values of current text and current choice
  std::string currentText = "intro";
  std::string currentChoice = "openingChoice";

  // Loop until an ending to the game is reached
  while (!ending)
  {
    // Section to check if the current text or choices need to be updated based on the scores of any scene item
    PlTerm_var item;
    PlTerm_var score;
    PlTerm_var newText;
    PlTerm_var newLabel;
    // Checks if the story text needs to be updating by calling textchange
    PlQuery q("textchange", PlTermv(PlTerm_atom(currentText), item, score, newText));
    while( q.next_solution() )
    {
      if (sceneItemMap[item.as_string()].getScore() == score.as_int())
      {
        textMap[currentText].setText(newText.as_string());
      }
    }
    // Checks if a new choice needs to be added by calling choicechange
    if (PlCall("choicechange", PlTermv(PlTerm_atom(currentChoice), item, score, newText, newLabel)))
    {
      if (sceneItemMap[item.as_string()].getScore() == score.as_int())
      {
        cout << newText.as_string();
        choiceMap[currentChoice].addOption(newLabel.as_string(), newText.as_string());
      }
    }
    // Output and user input section
    validChoice = true;
    cout << "\n" << textMap[currentText] << "\n" << endl;
    cout << choiceMap[currentChoice] << endl;
      // loop until valid input for option selection is received
    do
    {
      cout << "Choice: ";
      cin >> choiceSelect;
      // check if the user wants to go back a choice
      if (choiceSelect == -1)
      {
        // if so, use prolog query to determine what the previous choice they made was
        PlTerm_var newChoice;
        PlCall("choice", PlTermv(newChoice, PlTerm_atom(currentText)));
        currentChoice = newChoice.as_string();
        cout << "\n" << choiceMap[currentChoice] << endl;
        cout << "Choice: ";
        cin >> choiceSelect;
      }
      try {
        cout << choiceMap[currentChoice].at(choiceSelect - 1).getText();
        validChoice = true;
      }
      // if std::out_of_range is thrown, request user input again
      catch (std::out_of_range)
      {
        cout << "Invalid choice. Please select a valid option." << endl;
        validChoice = false;
      }
    }
    while (!validChoice);
      // update current text and current choice to the new text and choice that follow the user's selected option
    currentText = choiceMap[currentChoice].at(choiceSelect - 1).getLabel();
    currentChoice = textMap[currentText].getChoice();

    // Ending section
    if (currentChoice == "ending")
    {
      // Determine which ending sections should be outputted based on various scores
      ending = true;
      PlTerm_var currentItem;
      PlTerm_var currentScore;
      PlTerm_var finalText;
      PlQuery q("ending", PlTermv(currentItem, currentScore, finalText));
      while( q.next_solution() )
      {
        // Print out appropriate ending sections
        if (sceneItemMap[currentItem.as_string()].getScore() == currentScore.as_int())
        {
          cout << finalText.as_string();
        }
      }
      cout << "\n\nThis is the end of the story for now - thank you for trying out this program!" << endl;
    }
    // Section to check for any changes that need to be made before proceeding
    else 
    {
      // Score change section
        // call the scorechange predicate to determine if the current text results in any character's score being changed
      PlQuery q("scorechange", PlTermv(PlTerm_atom(currentText), item, score));
      while( q.next_solution() )
      {
        // update the score of the character who experiences a score change accordingly
        sceneItemMap[item.as_string()].changeScore(score.as_int());
      }

      // Section to check if the user is returning to a choice they've gone through before
        // call the comesfrompath predicate to determine if the current text the user is on comes from the choice that follows
      if (PlCall("comesfrompath", PlTermv(PlTerm_atom(currentChoice), PlTerm_atom(currentText))))
      {
        // loop through the number of options the choice holds
        for (size_t i = 0; i < choiceMap[currentChoice].getNumOptions(); i++)
        {
          // check to see if any of those individual options provide a path to the text the user is currently on by calling the comesfrompath predicate again
          if (PlCall("comesfrompath", PlTermv(PlTerm_atom(choiceMap[currentChoice].at(i).getLabel()), PlTerm_atom(currentText))))
          {
            // if so, remove the option
            choiceMap[currentChoice].removeOption(i);
          }
        }
      }
    }
  }

  return 0;
}