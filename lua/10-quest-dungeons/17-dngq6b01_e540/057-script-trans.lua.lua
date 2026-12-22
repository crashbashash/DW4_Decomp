-- matz09.lua, matz12.lua
-- When all players stand in this exit and no scene is playing, asks whether to go on; the first answer runs
-- trans.lua, which moves them to the block linked to exit 3 of the current one. Any other answer lets them act again.
g_StChangeKind = "stay"
if be:MATisAllPlayer() == 1 and be:DMgetCount() == 0 then
    local local_0 = 3
    g_destMapBlock = g_mapLink[g_curMapBlock][local_0]
    local playerNo = be:MATgetPlayerNo()
    g_pNo = playerNo
    if be:SYSctlPlayer("HP", "GETHP", playerNo, 0) <= 0 then
        return
    end
    be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_BHLFOUT30")
    be:sd("PLAYER", nil, -1, "OFCTRL")
    be:sd("ENEMY", nil, -1, "OFCTRL")
    be:DMsetSD("MODELCTRL", "i_zzstchgwb", playerNo, "GENERATE", "SQ_OPEN", 10)
    be:DMsetSD("SELECTCTRL", "i_zzstchgwn", playerNo, "GENERATE", 10)
    be:DMchkSD("SELECTCTRL", "i_zzstchgwn", playerNo, "ISEND", "!=0")
    be:DMchkSD("SELECTCTRL", "i_zzstchgwn", playerNo, "ISEND", "==0")
    be:DMsetSD("MODELCTRL", "i_zzstchgwb", playerNo, "SQ_CLOSE")
    be:DMswtSD("SELECTCTRL", "i_zzstchgwn", playerNo, "GETSELECT")
    be:DMcase(0)
    be:DMsetLua("trans.lua")
    be:DMcase(1)
    be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "SQ_BHLFIN30", 10)
    be:DMsetSD("MODELCTRL", nil, -1, "ONCTRL", 30)
    be:DMcase(-1)
    be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "SQ_BHLFIN30", 10)
    be:DMsetSD("MODELCTRL", nil, -1, "ONCTRL", 30)
    be:DMswtEnd()
    be:DMrun()
end
