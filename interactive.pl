% Interactive.pl - file storing all the Prolog rules and facts that govern the logic of this program

% Path facts - links each piece of story text to the choice that follows
path(intro, openingChoice).
path(must, goBackChoice).
path(far, goBackChoice).
path(save, saveChoice).
path(guardian, stayChoice).
path(pay, saveChoice).
path(orpheus, orpheusChoice).
path(deserve, deserveChoice).
path(power, drownChoice).
path(swim, drownChoice).
path(whynot, desperationChoice).
path(same, stayChoice).
path(different, desperationChoice).
path(cantsay, desperationChoice).
path(believe, desperationChoice).
path(pity, pityChoice).
path(cross, drownChoice).

% Choice facts - links each choice to all the different options that follow it
choice(openingChoice, must).
choice(openingChoice, far).
choice(openingChoice, why).
choice(goBackChoice, save).
choice(goBackChoice, guardian).
choice(goBackChoice, pay).
choice(saveChoice, orpheus).
choice(saveChoice, willing).
choice(saveChoice, deserve).
choice(stayChoice, power).
choice(stayChoice, swim).
choice(orpheusChoice, whynot).
choice(orpheusChoice, same).
choice(deserveChoice, different).
choice(deserveChoice, cantsay).
choice(deserveChoice, believe).
choice(desperationChoice, pity).
choice(desperationChoice, please).
choice(desperationChoice, cross).
choice(pityChoice, thedead).
choice(pityChoice, cross).
choice(drownChoice, sobeit).

% Text/choice change facts - places where the text or choices change depending on the values of character scores or environment state
textchange(please, ferryman, -1, "Ferryman: Pleading will not serve you.").
textchange(please, ferryman, -2, "Ferryman: Pleading will not serve you.").
textchange(please, ferryman, -3, "Ferryman: He begged as well. I would cut out my own tongue before I let in another who begged like him again.").
textchange(please, ferryman, -4, "Ferryman: He begged as well. I would cut out my own tongue before I let in another who begged like him again.").

choicechange(pityChoice, aesyle, 1, "Aesyle: But you pity them, don't you? The dead.", thedead).

% Score change facts - links the piece of text that results in a scene item score changing, the appropriate scene item, and the value of the score change
scorechange(guardian, ferryman, -1).
scorechange(orpheus, ferryman, -3).
scorechange(cantsay, ferryman, -1).
scorechange(power, ferryman, -1).
scorechange(whynot, ferryman, -1).
scorechange(believe, aesyle, 1).
scorechange(thedead, aesyle, 1).
scorechange(guardian, river, 1).
scorechange(believe, river, 1).
scorechange(power, river, 1).
scorechange(swim, river, 1).

% Ending facts - determines based on various scores what ending to output
ending(river, 0, "\n\nThe river lies before you, quiet as ever, a faint sheen of mist shining on its surface. All around it, violets rustle softly into the darkness.\n").
ending(river, 1, "\n\nThe river murmurs into the darkness as it flows past you, shadows seething beneath its surface. All around it, violets flutter in a wind that smells faintly of rot.\n").
ending(river, 2, "\n\nThe river rushes past you, what was once a placid stretch of water contorting into turbulent flows and eddies of foam, the shadows within it swirling feverishly. All around it, the violets staining its banks stand as still and silent as ghosts.\n").
ending(aesyle, 0, "You take a step towards it, your stomach knotting within you.\n").
ending(aesyle, 1, "You take a step towards it, your breath trembling in the cool air.\n").
ending(aesyle, 2, "You take a step towards it, drawn to it by some power you cannot name.\n").
ending(ferryman, 0, "The ferryman watches you from his place beside his skiff, silent as death. There is something in his dark eyes almost akin to sorrow, if you are not mistaken.").
ending(ferryman, -1, "The ferryman watches you from his place beside his skiff, silent as death. His dark eyes yield nothing.").
ending(ferryman, -2, "The ferryman watches you from his place beside his skiff, silent as death. His dark eyes yield nothing.").
ending(ferryman, -3, "The ferryman watches you from his place beside his skiff, silent as death. His dark eyes hold a hint of flame.").
ending(ferryman, -4, "The ferryman watches you from his place beside his skiff, silent as death. His dark eyes hold a hint of flame.").

% Comesfrompath rule - determines if the current location of the player in the game comes from any given origin point

% Base cases - if there is a direct link between the origin and the current location, or if they are the same

comesfrompath(Origin, CurrentLocation) :- Origin = CurrentLocation.

comesfrompath(Origin, CurrentLocation) :- path(Origin, CurrentLocation).

comesfrompath(Origin, CurrentLocation) :- choice(Origin, CurrentLocation).

% Recursive cases - if there are intermediate locations between the origin and the current location
comesfrompath(Origin, CurrentLocation) :- ischoice(CurrentLocation), path(Intermediary, CurrentLocation), comesfrompath(Origin, Intermediary).

comesfrompath(Origin, CurrentLocation) :- istext(CurrentLocation), choice(Intermediary, CurrentLocation), comesfrompath(Origin, Intermediary).

% Helper predicates
% ischoice - checks if a label is a choice
ischoice(Label) :- choice(Label, _).

% istext - checks if a label is text
istext(Label) :- choice(_, Label).