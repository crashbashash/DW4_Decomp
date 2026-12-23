-- de2_f_devl22.lua
-- Called by the sequence SQ_SATELLITE of the boss model f_devl22: if the two f_devl24 parts are not out, Devimon's
-- part f_devl23, there since the start of the fight, plays SQ_CHANGE and they appear left and right of the arena's
-- middle. chk_x_041fblst01a.lua later sends them away and brings f_devl23 back. What the parts and the two sequences
-- look like is not known.

-- g_arm: 1 while the f_devl24 parts are not in use, 0 while they are out. chk_x_041fblst01a.lua sets it back to 1
-- when they leave.
if not g_arm then
    g_arm = 1
end
-- g_DRILLchk: how often chk_x_041fblst01a.lua has switched the two parts on again; at 1 or more it sends them away.
if not g_DRILLchk then
    g_DRILLchk = 0
end
if g_arm == 1 and be:MDLisLive("f_devl24", 0) == 0 and be:MDLisLive("f_devl24", 1) == 0 then
    g_arm = 0
    be:sd("MODELCTRL", "f_devl23", 0, "SQ_CHANGE")
    g_DRILLchk = 0
    -- The two copies stand 50 units to either side of the middle, turned in opposite directions. Their blows are
    -- followed up in bht_f_devl24.lua.
    be:sd("MODELCTRL", "f_devl24", 0, "GENERATE", "V<50.0,40.0,0.0>/V<0.0,-90.0,0.0>/SQ_ENTR", 0)
    be:sd("MODELCTRL", "f_devl24", 1, "GENERATE", "V<-50.0,40.0,0.0>/V<0.0,90.0,0.0>/SQ_ENTR", 0)
end
