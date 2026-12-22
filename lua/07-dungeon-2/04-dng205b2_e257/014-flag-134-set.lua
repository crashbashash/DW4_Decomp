-- gene02.lua
-- When enemy group 2 is finished, starts it again as long as tower 0 (g_d2dktower) has not been destroyed (flag 173).
-- After that it sets flag 134, so that the group does not come again.
if be:FLGisOn(173) ~= 1 then
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-02", 1)
else
    be:FLGset(134, 1)
end
