-- sinka05.lua
-- Unlocks digivolution entry 5 for the player who is talking to the Digi-Elf, then shows a message and closes the
-- talk.
be:SYSctlShinka("SETSHINKA", g_messPlayerNo, 5)
mswk80072 = "TALKFONT02/font00/I<93>"
funcOneMessage(mswk80072)
funcCloseMessage("talk", "n_digilff", "デジルフ")
be:DMrun()
