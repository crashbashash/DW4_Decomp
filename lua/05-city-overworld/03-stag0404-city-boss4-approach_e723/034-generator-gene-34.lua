-- matd06.lua
-- Once all players stand in the area, starts enemy group 34, plays the switch-off sequence of moving box 2
-- (g_mvbox2z04) and makes the invisible wall there solid. Happens only once per visit to the stage.
if be:MATisAllPlayer() == 1 and g_IFLG09 ~= 1 then
    be:sd("GENERATER", nil, -1, "START", "GENE-34")
    be:sd("MODELCTRL", "g_mvbox2z04", 2, "SQ_SWOF1")
    be:sd("HITLANDMODEL", "hitmvbox2z042", 0, "ONHIT")
    g_IFLG09 = 1
end
