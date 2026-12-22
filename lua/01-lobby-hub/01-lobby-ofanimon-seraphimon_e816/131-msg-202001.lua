-- bML02016.lua
-- Third of the three explanations by the lobby's HP and MP staff member (n_digilff), four pages long; then the scene
-- runs bML02017, which asks whether to return to the topics.
mswk202001 = "TALKFONT02/font00/I<41>"
funcOneMessage(mswk202001)
mswk202002 = "TALKFONT02/font00/I<42>"
funcOneMessage(mswk202002)
mswk202003 = "TALKFONT02/font00/I<43>"
funcOneMessage(mswk202003)
mswk202004 = "TALKFONT02/font00/I<40>"
funcOneMessage(mswk202004)
be:DMsetLua("bML02017.lua")
be:DMrun()
