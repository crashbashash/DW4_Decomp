-- bML02100.lua
-- Follows an explanation by the armor board staff member (n_digilff) in the lobby: shows a page and offers two
-- choices. The first leads back into the talk, the second shows a last page and closes it.
mswk203971 = "TALKFONT02/font00/I<25>"
funcOneMessage(mswk203971)
mswk20398 = "TALKFONT02/font01/I<0>"
mswk20399 = "TALKFONT02/font02/I<205>"
mswk20400 = "TALKFONT02/font00/I<226>"
funcChoiceMessage(mswk20398, mswk20399)
be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
be:DMcase(0)
be:DMsetLua("bML02111.lua")
be:DMcase(1)
funcOneMessage(mswk20400)
funcCloseMessage("talk", "n_digilff", "アーマ・ボード・スタッフ")
be:DMswtEnd()
be:DMrun()
