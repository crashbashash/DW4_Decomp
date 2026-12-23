-- bML02069.lua
-- Topic menu in the lobby talk with the battle system staff member (n_digilfm): shows a page and offers three topics,
-- namely the types of attacks, regular attacks and MP techniques. Each choice runs the script with its explanation,
-- bML02070 to bML02072.

-- The page before the choices. The other topic menus of the lobby staff show this same text; its wording is not given
-- here.
mswk203241 = "TALKFONT02/font00/I<3>"
funcOneMessage(mswk203241)
mswk20325 = "TALKFONT02/font01/I<158>"
mswk20326 = "TALKFONT02/font02/I<159>"
mswk20327 = "TALKFONT02/font03/I<160>"
funcChoiceMessage(mswk20325, mswk20326, mswk20327)
-- Goes on by the line the player chose, counted from 0. A cancelled choice (-1) has no case here.
be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
be:DMcase(0)
be:DMsetLua("bML02070.lua")
be:DMcase(1)
be:DMsetLua("bML02071.lua")
be:DMcase(2)
be:DMsetLua("bML02072.lua")
be:DMswtEnd()
be:DMrun()
