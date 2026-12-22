-- sinka11.lua
-- Unlocks digivolution entry 11 for the player who is talking to the Digi-Elf, then shows a message and closes the
-- talk.
be:SYSctlShinka("SETSHINKA", g_messPlayerNo, 11)
mswk80078 = "TALKFONT02/font00/I<99>"
funcOneMessage(mswk80078)
funcCloseMessage("talk", "n_digilff", "デジルフ")
be:DMrun()
