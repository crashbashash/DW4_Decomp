-- ws1_f_devl1.lua
-- Called by a sequence of Devimon: marks the warp position he last took as free again in the script's list of
-- positions, if he has taken one.
if g_f_devl1Pos then
    g_Poschk[g_f_devl1Pos] = 0
end
