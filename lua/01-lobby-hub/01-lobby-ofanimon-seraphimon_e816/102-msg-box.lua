-- aim_n_vmon.lua, aim_n_agumon.lua, aim_n_leomon.lua, aim_n_digilff.lua, aim_n_dorumon.lua, aim_n_girumon.lua
-- Fallback for lobby characters without a walking route, among them Leomon, Agumon and Digi-Elf: if such a model asks
-- for a target to walk to, a debug message reports an odd copy number and the target becomes the stage's origin.
if be:MDLisCallName("WPos") then
    be:MsgBox("おかしなRamNoが返ってます")
    be:MDLsetWorldPosTarget(0, 0, 0)
end
