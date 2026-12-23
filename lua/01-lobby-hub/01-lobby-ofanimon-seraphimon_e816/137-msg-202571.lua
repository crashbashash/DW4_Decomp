-- bML02039.lua
-- First of the four explanations by the lobby's basic parameter staff member (n_digilff), chosen in bML02038: four
-- pages on Strength, which raises the damage done with weapon units, and how to increase it. Then the scene runs
-- bML02043, which asks whether to return to the topics or end the talk.
mswk202571 = "TALKFONT02/font00/I<88>"
funcOneMessage(mswk202571)
mswk202572 = "TALKFONT02/font00/I<89>"
funcOneMessage(mswk202572)
mswk202573 = "TALKFONT02/font00/I<90>"
funcOneMessage(mswk202573)
mswk202574 = "TALKFONT02/font00/I<91>"
funcOneMessage(mswk202574)
be:DMsetLua("bML02043.lua")
be:DMrun()
