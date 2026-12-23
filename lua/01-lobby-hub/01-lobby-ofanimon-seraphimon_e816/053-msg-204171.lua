-- bML02107.lua
-- Menu of topics in the lobby talk with the weapon unit staff member (n_digilfm): weapon units in general, the ones a
-- Digimon starts with, changing them, and the colors of their names. Each line runs the script with its explanation.
mswk204171 = "TALKFONT02/font00/I<3>"
funcOneMessage(mswk204171)
mswk20418 = "TALKFONT02/font01/I<238>"
mswk20419 = "TALKFONT02/font02/I<239>"
mswk20420 = "TALKFONT02/font03/I<240>"
mswk20421 = "TALKFONT02/font04/I<241>"
funcChoiceMessage(mswk20418, mswk20419, mswk20420, mswk20421)
-- Goes on by the line chosen by the player who leads the talk; the first line is 0.
be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
-- Weapon units in general.
be:DMcase(0)
be:DMsetLua("bML02096.lua")
-- The weapon units a Digimon starts with.
be:DMcase(1)
be:DMsetLua("bML02108.lua")
-- Changing weapon units.
be:DMcase(2)
be:DMsetLua("bML02109.lua")
-- What the colors of the names mean.
be:DMcase(3)
be:DMsetLua("bML02110.lua")
be:DMswtEnd()
be:DMrun()
