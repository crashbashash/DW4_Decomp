-- wap_f_devl1.lua
-- Called by a sequence of Devimon when he warps: moves him to a random one of six places at the edge of the arena,
-- never the one he was at. When it is called as 'out', the sequence he reappears with depends on whether f_devl1b or
-- e_mecha4bs models are still there; as 'out1' it is always SQ_WARPOUT2.
local local_0
local local_1
if not g_f_devl1Pos then
    g_f_devl1Pos = 0
end
-- g_act 1: Devimon is at the edge of the arena. p2w_f_devl1c.lua asks for it before it lets him warp in again.
g_act = 1
-- g_Poschk notes which place is taken: the old one becomes free here, the new one is marked at the end. None of the
-- scripts shown here decides anything by it.
g_Poschk[g_f_devl1Pos] = 0
-- If chance gives the place he is at, the next one is taken, and after the last the first.
local_1 = be:SYSgetRandom(6)
if g_f_devl1Pos == local_1 then
    local_1 = local_1 + 1
    if local_1 > 5 then
        local_1 = 0
    end
end
-- Two places on each of three sides, facing the middle.
if local_1 == 0 then
    local_0 = "V<-148.67,10.0,24.0>/V<0.0,90.0,0.0>"
elseif local_1 == 1 then
    local_0 = "V<-148.67,10.0,-25.0>/V<0.0,90.0,0.0>"
elseif local_1 == 2 then
    local_0 = "V<-24.21,10.0,-150.0>/V<0.0,0.0,0.0>"
elseif local_1 == 3 then
    local_0 = "V<26.87,10.0,-150.0>/V<0.0,0.0,0.0>"
elseif local_1 == 4 then
    local_0 = "V<146.36,10.0,-25.0>/V<0.0,-90.0,0.0>"
elseif local_1 == 5 then
    local_0 = "V<146.36,10.0,24.0>/V<0.0,-90.0,0.0>"
end
be:sd("MODELCTRL", "f_devl1", 0, "MOVETRANS", local_0)
-- 'out' comes from SQ_DROUND1 and SQ_DROUND2, with which he leaves the middle, for example after his attack.
if be:MDLisCallName("out") == 1 then
    -- Clears the mark that hit_f_devl1.lua sets at a fatal hit, so that he can be called back by p2w_f_devl1c.lua.
    g_devlDmgChk = 0
    local local_2
    local local_3 = 0
    for ramNo = 0, 2 do
        if be:MDLisLive("e_mecha4bs", ramNo) == 1 then
            local_3 = 1
        end
    end
    -- Half a second later: SQ_WARPOUT if none of his helpers is left, SQ_WARPOUT1 if some are. How the two differ to
    -- the eye is not known.
    if g_devl1blive == 0 and local_3 == 0 then
        be:sd("MODELCTRL", "f_devl1", 0, "SQ_WARPOUT", 30)
    else
        be:sd("MODELCTRL", "f_devl1", 0, "SQ_WARPOUT1", 30)
    end
-- 'out1' comes from SQ_WARPIN. He reappears after a second with SQ_WARPOUT2, whatever helpers there are; how that
-- differs from the other two is not known.
elseif be:MDLisCallName("out1") == 1 then
    be:sd("MODELCTRL", "f_devl1", 0, "SQ_WARPOUT2", 60)
end
g_Poschk[local_1] = 1
g_f_devl1Pos = local_1
