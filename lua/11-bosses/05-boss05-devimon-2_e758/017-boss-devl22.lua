-- de9_f_devl21.lua
-- Called by a sequence of the Devimon part f_devl21: tells the boss model f_devl22, if it is there, to play its
-- head-up sequence.
if be:MDLisLive("f_devl22", 0) == 1 then
    be:sd("MODELCTRL", "f_devl22", 0, "SQ_HEADUP")
end
