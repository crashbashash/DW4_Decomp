-- matt09.lua
-- When a player enters the area, takes away enemy groups 1, 2, 4, 5, 6, 8 and 10, which still count as to come, and
-- switches fire floor 3 on. Groups other than 1 start again, if not yet finished, when a player enters their own area
-- (matg02, matg04 and so on); the area of matg01 is switched off after its first use. When nobody is in the area, the
-- fire floor is switched off.
if be:MATisPlayer() == 1 then
    -- Living enemies of these groups vanish too. Groups 3, 7 and 9 are left alone; why just these is not known.
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-01")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-02")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-04")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-05")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-06")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-08")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-10")
    -- The floor's waiting sequence goes on from its label ON, with fire; OFF below is without.
    be:sd("MODELCTRL", "g_dfirefloor", 3, "SETLABEL", "SQ_WAIT/ON")
else
    be:sd("MODELCTRL", "g_dfirefloor", 3, "SETLABEL", "SQ_WAIT/OFF")
end
