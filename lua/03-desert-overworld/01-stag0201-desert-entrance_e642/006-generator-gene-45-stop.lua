-- off_g_darktower.lua
-- Called by a sequence of the Dark Tower when it goes off: enemy group 45 makes no more enemies, unless the script
-- variable g_lFLG10 is 1.
if g_lFLG10 ~= 1 then
    be:sd("GENERATER", nil, -1, "STOP", "GENE-45")
end
