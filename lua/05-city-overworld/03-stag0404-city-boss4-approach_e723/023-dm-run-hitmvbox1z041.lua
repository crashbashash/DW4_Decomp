-- gene16.lua
-- Runs when enemy group 16 is finished: switches on moving box 1 of the first kind (g_mvbox1z04) and, once its
-- movement has ended, removes the invisible wall there.
be:sd("MODELCTRL", "g_mvbox1z04", 1, "SQ_SWON2")
be:DMchkSD("MODELCTRL", "g_mvbox1z04", 1, "ISSEQNAME", "SQ_SWON2", "==0")
be:DMchkSD("MODELCTRL", "g_mvbox1z04", 1, "ISSEQNAME", "SQ_SWON2", "!=0")
be:DMsetSD("HITLANDMODEL", "hitmvbox1z041", 0, "OFFHIT")
be:DMrun()
