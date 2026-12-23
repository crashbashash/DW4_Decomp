-- chk_x_041fblst01a.lua
-- Called by the attack sequence of the effect x_041fblst01a; only copy 0 acts, and only while both f_devl24 parts of
-- Devimon are out. The first time it switches the two parts on again for a second go; the next time it sends them
-- away and brings back the part f_devl23, which is there from the start of the fight. What the effect and the parts
-- look like is not known.

-- g_arm: 1 while the f_devl24 parts are not in use, 0 from the moment de2_f_devl22.lua brings them in until they are
-- sent away here.
if not g_arm then
    g_arm = 1
end
-- g_DRILLchk: how often the two parts have been switched on again since they came; de2_f_devl22.lua sets it back to
-- 0.
if not g_DRILLchk then
    g_DRILLchk = 0
end
local ramNo = be:MDLgetRamNo()
-- Each copy of the effect calls the script; as only copy 0 passes, several copies at once do not count as several
-- goes.
if ramNo == 0 and g_arm == 0 and be:MDLisLive("f_devl24", 0) == 1 and be:MDLisLive("f_devl24", 1) == 1 then
    -- They have had their second go: both leave, f_devl23 returns, and the parts can be called in again.
    if g_DRILLchk >= 1 then
        be:sd("MODELCTRL", "f_devl24", 0, "SQ_EXIT")
        be:sd("MODELCTRL", "f_devl24", 1, "SQ_EXIT")
        g_arm = 1
        be:sd("MODELCTRL", "f_devl23", 0, "SQ_ENTR")
    else
        -- First time: count it and switch both parts on once more. bht_f_devl24.lua switches them off when one
        -- touches somebody.
        g_DRILLchk = g_DRILLchk + 1
        be:sd("MODELCTRL", "f_devl24", 0, "SQ_SWON", 0)
        be:sd("MODELCTRL", "f_devl24", 1, "SQ_SWON", 0)
    end
end
