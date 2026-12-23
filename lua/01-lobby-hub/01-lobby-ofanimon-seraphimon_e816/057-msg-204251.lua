-- bML02111.lua
-- Menu of topics in the lobby talk with the armor board staff member (n_digilff): armor boards in general, changing
-- the equipment, and the colors of item names. Each line runs the script with its explanation.
mswk204251 = "TALKFONT02/font00/I<3>"
funcOneMessage(mswk204251)
mswk20426 = "TALKFONT02/font01/I<249>"
mswk20427 = "TALKFONT02/font02/I<250>"
-- The same text as the line about colors in the weapon unit menu (bML02107).
mswk20428 = "TALKFONT02/font03/I<241>"
funcChoiceMessage(mswk20426, mswk20427, mswk20428)
-- Goes on by the line chosen by the player who leads the talk; the first line is 0.
be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
-- Armor boards in general.
be:DMcase(0)
be:DMsetLua("bML02099.lua")
-- Changing the equipment.
be:DMcase(1)
be:DMsetLua("bML02112.lua")
-- What the colors of the names mean.
be:DMcase(2)
be:DMsetLua("bML02113.lua")
be:DMswtEnd()
be:DMrun()
