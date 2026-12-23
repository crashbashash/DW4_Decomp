-- bML02015.lua
-- Second of the three explanations by the lobby's HP and MP staff member (n_digilff), chosen in bML02013: four pages
-- on ways to recover HP, namely disks, MP techniques, and the healing circles in the stages and in the lobby's
-- Terminal area. Then the scene runs bML02017, which asks whether to return to the topics.
mswk201991 = "TALKFONT02/font00/I<37>"
funcOneMessage(mswk201991)
mswk201992 = "TALKFONT02/font00/I<38>"
funcOneMessage(mswk201992)
mswk201993 = "TALKFONT02/font00/I<39>"
funcOneMessage(mswk201993)
mswk201994 = "TALKFONT02/font00/I<40>"
funcOneMessage(mswk201994)
be:DMsetLua("bML02017.lua")
be:DMrun()
