-- bom_f_devl1e.lua
-- Called by the attack sequence SQ_ATCK1 of f_devl1e, a separate model that Devimon's attack SQ_ATCKON1 moves to his
-- place and starts. If Devimon is there and still in that attack, makes him play SQ_DROUND1, which ends it and,
-- through wap_f_devl1.lua, warps him to the edge of the arena. What f_devl1e looks like is not known.

-- g_act 3: Devimon's attack SQ_ATCKON1 is running. wf1_f_devl1.lua sets it, and sets it back to 1 when SQ_DROUND1
-- calls that script.
if be:MDLisLive("f_devl1", 0) == 1 and g_act == 3 then
    be:sd("MODELCTRL", "f_devl1", 0, "SQ_DROUND1")
end
