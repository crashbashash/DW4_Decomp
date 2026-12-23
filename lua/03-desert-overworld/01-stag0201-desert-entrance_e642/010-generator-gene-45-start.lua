-- pon_g_darktower.lua
-- Called by the Dark Tower's sequence SQ_SWON. matd05.lua powers the tower on while a player is in the area around
-- it; enemy group 45, the tower's own, then starts or goes on. If g_lFLG10 is 1 nothing happens; what that variable
-- stands for is not known.
if g_lFLG10 ~= 1 then
    be:sd("GENERATER", nil, -1, "START", "GENE-45")
end
