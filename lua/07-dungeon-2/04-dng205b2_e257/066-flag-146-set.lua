-- gene14.lua
-- When enemy group 14 is finished, restarts it as long as flag 173 is off; the stage places tower 0 (g_d2dktower)
-- only while that flag is off. With flag 173 on, sets flag 146 instead, so that the group does not come again.
if be:FLGisOn(173) ~= 1 then
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-14", 1)
else
    be:FLGset(146, 1)
end
