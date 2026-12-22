-- gene43.lua
-- Runs when enemy group 43 is finished: switches on moving box 4 of the first kind (g_mvbox1z04) and, once its
-- movement has ended, removes the invisible wall there.
be:sd("MODELCTRL", "g_mvbox1z04", 4, "SQ_SWON1")
be:DMchkSD("MODELCTRL", "g_mvbox1z04", 4, "ISSEQNAME", "SQ_SWON1", "==0")
be:DMchkSD("MODELCTRL", "g_mvbox1z04", 4, "ISSEQNAME", "SQ_SWON1", "!=0")
be:DMsetSD("HITLANDMODEL", "hitmvbox1z044", 0, "OFFHIT")
be:DMrun()
