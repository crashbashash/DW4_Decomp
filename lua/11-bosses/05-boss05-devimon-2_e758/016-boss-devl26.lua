-- de8_f_devl21.lua
-- Called by the sequence SQ_FIRESCALE of the Devimon part f_devl21, which de4_f_devl22.lua puts in the middle of the
-- arena. The first two calls make the model f_devl26, placed by start.lua, change its scale, one step each; the third
-- makes it leave. What f_devl26 looks like, and whether its size matters for the fight, is not known.

-- g_devl26 counts the calls: unset before the first, 0 after it, 1 after the second. It is not set back here, so
-- later calls only send the exit again.
if not g_devl26 then
    -- By the names, 0102 is the step from size 1 to size 2 and 0203 the one from 2 to 3. Whether it grows or shrinks
    -- is not known.
    be:sd("MODELCTRL", "f_devl26", 0, "SQ_SCALE0102")
    g_devl26 = 0
elseif g_devl26 == 0 then
    be:sd("MODELCTRL", "f_devl26", 0, "SQ_SCALE0203")
    g_devl26 = 1
elseif g_devl26 == 1 then
    be:sd("MODELCTRL", "f_devl26", 0, "SQ_EXIT")
end
