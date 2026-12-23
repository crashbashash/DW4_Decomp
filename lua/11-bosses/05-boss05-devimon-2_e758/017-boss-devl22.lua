-- de9_f_devl21.lua
-- Called by the sequence SQ_DAMAGE01 of the Devimon part f_devl21, which de4_f_devl22.lua puts in the middle of the
-- arena with the boss's current HP: if the boss model f_devl22 is there, it plays SQ_HEADUP. By the names, the boss
-- raises its head when this part is hurt; what else the sequence does, and what the part looks like, is not known.
if be:MDLisLive("f_devl22", 0) == 1 then
    be:sd("MODELCTRL", "f_devl22", 0, "SQ_HEADUP")
end
