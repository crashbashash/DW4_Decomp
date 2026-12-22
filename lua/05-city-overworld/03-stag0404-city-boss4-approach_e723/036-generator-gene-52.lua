-- matd10.lua
-- Once all players stand in the area, starts enemy group 52, plays the switch-off sequence of moving box 4
-- (g_mvbox2z04) and makes the invisible wall there solid. Happens only once per visit to the stage.
if be:MATisAllPlayer() == 1 and g_IFLG11 ~= 1 then
    be:sd("GENERATER", nil, -1, "START", "GENE-52")
    be:sd("MODELCTRL", "g_mvbox2z04", 4, "SQ_SWOF1")
    be:sd("HITLANDMODEL", "hitmvbox2z044", 0, "ONHIT")
    g_IFLG11 = 1
end
