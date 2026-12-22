-- gene34.lua
-- When enemy group 34 is finished, plays the switch-on sequence of moving box 3 (g_mvbox1z04) and, once it has ended,
-- makes the invisible wall there passable, so that the players can go on.
be:sd("MODELCTRL", "g_mvbox1z04", 3, "SQ_SWON2")
be:DMchkSD("MODELCTRL", "g_mvbox1z04", 3, "ISSEQNAME", "SQ_SWON2", "==0")
be:DMchkSD("MODELCTRL", "g_mvbox1z04", 3, "ISSEQNAME", "SQ_SWON2", "!=0")
be:DMsetSD("HITLANDMODEL", "hitmvbox1z043", 0, "OFFHIT")
be:DMrun()
