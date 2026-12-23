-- bML02066.lua
-- Answer to the fourth topic in the menu of the ability and chip equipment staff member (bML02062), changing the
-- equipped item: chips come off when a weapon unit or armor board with Mods is switched and must be put back, in the
-- status screen or at the Digi-Lab. Then bML02067 offers to return to the topics or end the talk.
mswk203161 = "TALKFONT02/font00/I<155>"
funcOneMessage(mswk203161)
mswk203162 = "TALKFONT02/font00/I<156>"
funcOneMessage(mswk203162)
mswk203163 = "TALKFONT02/font00/I<157>"
funcOneMessage(mswk203163)
be:DMsetLua("bML02067.lua")
be:DMrun()
