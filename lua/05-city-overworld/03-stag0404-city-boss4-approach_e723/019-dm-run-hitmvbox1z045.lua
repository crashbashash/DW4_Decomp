-- gene52.lua
-- Runs when enemy group 52 is finished: switches on moving box 5 of the first kind (g_mvbox1z04) and, once its
-- movement has ended, removes the invisible wall there.
be:sd("MODELCTRL", "g_mvbox1z04", 5, "SQ_SWON2")
be:DMchkSD("MODELCTRL", "g_mvbox1z04", 5, "ISSEQNAME", "SQ_SWON2", "==0")
be:DMchkSD("MODELCTRL", "g_mvbox1z04", 5, "ISSEQNAME", "SQ_SWON2", "!=0")
be:DMsetSD("HITLANDMODEL", "hitmvbox1z045", 0, "OFFHIT")
be:DMrun()
