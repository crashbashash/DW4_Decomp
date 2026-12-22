-- sinka03.lua
-- Unlocks digivolution entry 3 for the player who is talking to the Digi-Elf, then shows a message and closes the
-- talk.
be:SYSctlShinka("SETSHINKA", g_messPlayerNo, 3)
mswk80070 = "TALKFONT02/font00/I<91>"
funcOneMessage(mswk80070)
funcCloseMessage("talk", "n_digilff", "デジルフ")
be:DMrun()
