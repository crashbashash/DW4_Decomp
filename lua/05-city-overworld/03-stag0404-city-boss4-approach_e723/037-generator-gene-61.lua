-- matd12.lua
-- Once all players stand in the area, starts enemy group 61, plays the switch-off sequence of moving box 5
-- (g_mvbox2z04) and makes the invisible wall there solid. Happens only once per visit to the stage.
if be:MATisAllPlayer() == 1 and g_IFLG12 ~= 1 then
    be:sd("GENERATER", nil, -1, "START", "GENE-61")
    be:sd("MODELCTRL", "g_mvbox2z04", 5, "SQ_SWOF2")
    be:sd("HITLANDMODEL", "hitmvbox2z045", 0, "ONHIT")
    g_IFLG12 = 1
end
