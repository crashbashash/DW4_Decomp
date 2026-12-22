-- matd04.lua
-- When all players have entered the area, starts enemy group 25 once, switches moving box 1 of the second kind
-- (g_mvbox2z04) back and puts its invisible wall up again.
if be:MATisAllPlayer() == 1 and g_IFLG08 ~= 1 then
    be:sd("GENERATER", nil, -1, "START", "GENE-25")
    be:sd("MODELCTRL", "g_mvbox2z04", 1, "SQ_SWOF2")
    be:sd("HITLANDMODEL", "hitmvbox2z041", 0, "ONHIT")
    g_IFLG08 = 1
end
