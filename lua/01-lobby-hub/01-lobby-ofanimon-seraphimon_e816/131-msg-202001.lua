-- bML02016.lua
-- Third of the three explanations by the lobby's HP and MP staff member (n_digilff), chosen in bML02013: how to
-- recover MP with disks and circles, and that a technique cannot be used without enough MP. Then the scene runs
-- bML02017, which asks whether to return to the topics.
mswk202001 = "TALKFONT02/font00/I<41>"
funcOneMessage(mswk202001)
mswk202002 = "TALKFONT02/font00/I<42>"
funcOneMessage(mswk202002)
mswk202003 = "TALKFONT02/font00/I<43>"
funcOneMessage(mswk202003)
-- The same page that ends the HP explanation (bML02015): the Heal Circle in the lobby's Terminal area. It fits here
-- too, as Heal Circles also recover MP.
mswk202004 = "TALKFONT02/font00/I<40>"
funcOneMessage(mswk202004)
be:DMsetLua("bML02017.lua")
be:DMrun()
