-- sinka06.lua
-- Unlocks digivolution entry 6 for the player who is talking to the Digi-Elf, then shows a message and closes the
-- talk.
be:SYSctlShinka("SETSHINKA", g_messPlayerNo, 6)
mswk80073 = "TALKFONT02/font00/I<94>"
funcOneMessage(mswk80073)
funcCloseMessage("talk", "n_digilff", "デジルフ")
be:DMrun()
