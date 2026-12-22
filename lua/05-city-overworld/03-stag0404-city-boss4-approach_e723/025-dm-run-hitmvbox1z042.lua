-- gene25.lua
-- Runs when enemy group 25 is finished: switches on moving box 2 of the first kind (g_mvbox1z04) and, once its
-- movement has ended, removes the invisible wall there.
be:sd("MODELCTRL", "g_mvbox1z04", 2, "SQ_SWON1")
be:DMchkSD("MODELCTRL", "g_mvbox1z04", 2, "ISSEQNAME", "SQ_SWON1", "==0")
be:DMchkSD("MODELCTRL", "g_mvbox1z04", 2, "ISSEQNAME", "SQ_SWON1", "!=0")
be:DMsetSD("HITLANDMODEL", "hitmvbox1z042", 0, "OFFHIT")
be:DMrun()
