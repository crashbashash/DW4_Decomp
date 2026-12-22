-- gene61.lua
-- Runs when enemy group 61 is finished: switches on the floating island (g_flislandz04) and, once its movement has
-- ended, removes the invisible wall there and powers up the boss gate.
be:sd("MODELCTRL", "g_flislandz04", 0, "SQ_SWON")
be:DMchkSD("MODELCTRL", "g_flislandz04", 0, "ISSEQNAME", "SQ_SWON", "==0")
be:DMchkSD("MODELCTRL", "g_flislandz04", 0, "ISSEQNAME", "SQ_SWON", "!=0")
be:DMsetSD("HITLANDMODEL", "hitflislandz04", 0, "OFFHIT")
be:DMsetSD("MODELCTRL", "g_dbossgate", 0, "SQ_POWERON")
be:DMrun()
