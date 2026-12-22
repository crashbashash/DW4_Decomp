-- mate00.lua
-- Ambush in an area of the fortress hub: once all players stand in it, breaking gate 0 shuts and enemy group 7 comes.
-- Happens once per visit, and only while flag 43 is off, which is set when that group is finished.
if be:MATisAllPlayer() == 1 and be:FLGisOn(43) == 0 and g_IFLG03 ~= 1 and be:DMgetCount() == 0 then
    g_IFLG03 = 1
    be:sd("PLAYER", nil, -1, "OFCTRL")
    be:sd("ENEMY", nil, -1, "OFCTRL")
    be:DMsetSD("MODELCTRL", "g_breakinggatez05", 0, "SQ_SWOF")
    be:DMsetSD("HITLANDMODEL", "hitbreakinggatez050", 0, "ONHIT")
    be:DMchkSD("MODELCTRL", "g_breakinggatez05", 0, "ISSEQNAME", "SQ_SWOF", "!=0")
    be:DMsetSD("GENERATER", nil, -1, "START", "GENE-07")
    be:DMsetSD("MODELCTRL", nil, -1, "ONCTRL", 60)
    be:DMrun()
end
