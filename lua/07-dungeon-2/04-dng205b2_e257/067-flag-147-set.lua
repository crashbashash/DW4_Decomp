-- gene15.lua
-- When enemy group 15 is finished, restarts it as long as flag 173 is off; the stage places tower 0 (g_d2dktower)
-- only while that flag is off. With flag 173 on, sets flag 147 instead, so that the group does not come again.
if be:FLGisOn(173) ~= 1 then
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-15", 1)
else
    be:FLGset(147, 1)
end
