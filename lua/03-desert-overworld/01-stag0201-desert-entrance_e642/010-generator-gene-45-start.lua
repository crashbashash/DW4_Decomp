-- pon_g_darktower.lua
-- Called by a sequence of the Dark Tower when it is powered on: starts enemy group 45, unless the script variable
-- g_lFLG10 is 1.
if g_lFLG10 ~= 1 then
    be:sd("GENERATER", nil, -1, "START", "GENE-45")
end
