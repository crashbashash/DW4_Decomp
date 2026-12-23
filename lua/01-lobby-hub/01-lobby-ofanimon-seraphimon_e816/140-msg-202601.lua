-- bML02042.lua
-- Last of the four explanations by the lobby's basic parameter staff member (n_digilff), chosen in bML02038: four
-- pages on Speed, which helps to hit enemies and to evade their attacks, and how to increase it. Then the scene runs
-- bML02043, which asks whether to return to the topics or end the talk.
mswk202601 = "TALKFONT02/font00/I<101>"
funcOneMessage(mswk202601)
mswk202602 = "TALKFONT02/font00/I<102>"
funcOneMessage(mswk202602)
mswk202603 = "TALKFONT02/font00/I<103>"
funcOneMessage(mswk202603)
mswk202604 = "TALKFONT02/font00/I<104>"
funcOneMessage(mswk202604)
be:DMsetLua("bML02043.lua")
be:DMrun()
