-- sinka12.lua
-- Unlocks digivolution entry 12 for the player who is talking to the Digi-Elf, then shows a message and closes the
-- talk.
be:SYSctlShinka("SETSHINKA", g_messPlayerNo, 12)
mswk80079 = "TALKFONT02/font00/I<100>"
funcOneMessage(mswk80079)
funcCloseMessage("talk", "n_digilff", "デジルフ")
be:DMrun()
