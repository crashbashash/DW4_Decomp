-- bML01051.lua
-- Part of the talk with the Digi-Elf (n_digilfm): the player takes or turns down the job of quest 8. Taking it runs
-- quest08.lua, which is empty in this stage, so no quest starts and nothing here closes the window; turning it down
-- gets one page in reply and ends the talk.
mswk20150 = "TALKFONT02/font01/I<91>"
mswk20151 = "TALKFONT02/font02/I<92>"
mswk20152 = "TALKFONT02/font00/I<93>"
funcChoiceMessage(mswk20150, mswk20151)
be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
be:DMcase(0)
-- Taken: quest08.lua was to start the quest, but it is empty in this stage.
be:DMsetLua("quest08.lua")
be:DMcase(1)
funcOneMessage(mswk20152)
funcCloseMessage("talk", "n_digilfm", "デジルフ")
be:DMswtEnd()
be:DMrun()
