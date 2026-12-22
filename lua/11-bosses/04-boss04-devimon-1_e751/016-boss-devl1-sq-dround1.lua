-- bom_f_devl1e.lua
-- Called by a sequence of the f_devl1e model: makes Devimon play SQ_DROUND1 if he is there and the fight is in action
-- state 3.
if be:MDLisLive("f_devl1", 0) == 1 and g_act == 3 then
    be:sd("MODELCTRL", "f_devl1", 0, "SQ_DROUND1")
end
