-- hit_g_sbutton.lua
-- The first time the button g_sbutton is hit, switches on the hidden lift and removes its invisible wall half a
-- second later. Further hits do nothing until the stage is entered again.
be:MDLsetDMGTurn(0)
if g_IFLG10 ~= 1 then
    be:sd("MODELCTRL", "g_hideliftz04", 0, "SQ_SWON")
    be:sd("HITLANDMODEL", "hithideliftz04", 0, "OFFHIT", 30)
    be:sd("MODELCTRL", "g_sbutton", 0, "SQ_ONLOOP")
    g_IFLG10 = 1
end
