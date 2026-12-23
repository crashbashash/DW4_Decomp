-- bML02040.lua
-- Second of the four explanations by the lobby's basic parameter staff member (n_digilff), chosen in bML02038: four
-- pages on Defense, which lowers the damage taken except from ranged attacks, and how to increase it. Then the scene
-- runs bML02043, which asks whether to return to the topics or end the talk.
mswk202581 = "TALKFONT02/font00/I<92>"
funcOneMessage(mswk202581)
mswk202582 = "TALKFONT02/font00/I<93>"
funcOneMessage(mswk202582)
mswk202583 = "TALKFONT02/font00/I<94>"
funcOneMessage(mswk202583)
mswk202584 = "TALKFONT02/font00/I<95>"
funcOneMessage(mswk202584)
be:DMsetLua("bML02043.lua")
be:DMrun()
