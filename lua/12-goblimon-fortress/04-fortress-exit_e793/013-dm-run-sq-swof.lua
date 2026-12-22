-- mate00.lua
-- The first time all players stand in the area, a scene shuts both breaking gates, makes their invisible walls solid
-- and starts enemy group 0, so the players are locked in for a fight.
if be:MATisAllPlayer() == 1 and g_IFLG02 ~= 1 and be:DMgetCount() == 0 then
    g_IFLG02 = 1
    be:sd("PLAYER", nil, -1, "OFCTRL")
    be:sd("ENEMY", nil, -1, "OFCTRL")
    be:DMsetSD("MODELCTRL", "g_breakinggatez05", 0, "SQ_SWOF")
    be:DMsetSD("MODELCTRL", "g_breakinggatez05", 1, "SQ_SWOF")
    be:DMsetSD("HITLANDMODEL", "hitbreakinggatez050", 0, "ONHIT")
    be:DMsetSD("HITLANDMODEL", "hitbreakinggatez051", 0, "ONHIT")
    be:DMchkSD("MODELCTRL", "g_breakinggatez05", 0, "ISSEQNAME", "SQ_SWOF", "!=0")
    be:DMsetSD("GENERATER", nil, -1, "START", "GENE-00", 15)
    be:DMsetSD("MODELCTRL", nil, -1, "ONCTRL", 60)
    be:DMrun()
end
