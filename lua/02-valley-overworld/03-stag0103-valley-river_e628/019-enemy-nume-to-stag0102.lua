-- matf00.lua
-- When a player enters the area while flag 489 is still off, plays the scene in which the two bombs go off, then
-- sends the players back to stag0102. Sets flag 489 so that it runs only once.
if be:MATisPlayer() == 1 and be:DMgetCount() == 0 and be:FLGisOn(489) == 0 then
    be:FLGset(489, 1)
    be:DMsetSD("CAMERA", nil, -1, "SETDEMOCAMERA", "bomb")
    be:sd("LAYERCTL", nil, -1, "SWITCH", "WN01/CLR")
    be:sd("LAYERCTL", nil, -1, "SWITCH", "WN00/CLR")
    be:sd("MODELCTRL", nil, -1, "OFCTRL")
    be:sd("ENEMY", nil, -1, "OFCTRL")
    be:sd("MODELCTRL", "e_nume", -1, "ONFREEZE")
    be:DMsetSD("MODELCTRL", "g_annihilativebomz06", 1, "SQ_SWON", 30)
    be:DMsetSD("MODELCTRL", "g_annihilativebomz06", 0, "SQ_SWON", 30)
    be:DMsetSD("MODELCTRL", "g_annihilativebomz06", 1, "SQ_FIRE", 150)
    be:DMsetSD("MODELCTRL", "g_annihilativebomz06", 0, "SQ_FIRE", 150)
    be:DMsetSD("MODELCTRL", "i_fadewhout", 0, "GENERATE", "SQ_WTOUT60", 220)
    be:DMchkSD("MODELCTRL", "i_fadewhout", 0, "ISRUN", "==0")
    be:DMchkSD("MODELCTRL", "i_fadewhout", 0, "ISSEQNAME", "SQ_WTOUT60", "==0")
    be:DMchkSD("MODELCTRL", "i_fadewhout", 0, "ISSEQNAME", "SQ_WTOUT60", "!=0")
    be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_STCHANGE01", 10)
    be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "!=0")
    be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "==0")
    be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISSEQNAME", "SQ_STCHANGELP", "==0")
    be:DMsetSD("NDMWPANEL", nil, -1, "NOHEALING", "I<0>")
    be:DMsetSD("NDMWPANEL", nil, -1, "NOGATEDISK", "I<0>")
    be:DMsetSD("PLAYERPOINT", nil, -1, "SETGENERATEPOS", "I<4>", 10)
    be:DMsetSD("STAGECTL", nil, -1, "NEXTSTAGE", "stag0102", 10)
    be:DMrun()
else
end
