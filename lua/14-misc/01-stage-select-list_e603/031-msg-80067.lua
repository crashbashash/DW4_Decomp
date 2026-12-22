-- sinka00.lua
-- Unlocks digivolution entry 0 for the player who is talking to the Digi-Elf, then shows a message and closes the
-- talk.
be:SYSctlShinka("SETSHINKA", g_messPlayerNo, 0)
mswk80067 = "TALKFONT02/font00/I<88>"
funcOneMessage(mswk80067)
funcCloseMessage("talk", "n_digilff", "デジルフ")
be:DMrun()
