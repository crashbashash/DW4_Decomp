-- gene10.lua
-- When enemy group 10 is finished, restarts it as long as flag 174 is off; the stage places tower 1 (g_d2dktower)
-- only while that flag is off. With flag 174 on, sets flag 142 instead, so that the group does not come again.
if be:FLGisOn(174) ~= 1 then
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-10", 1)
else
    be:FLGset(142, 1)
end
