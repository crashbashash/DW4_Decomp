-- gbox07.lua
-- When box group 7 is finished, starts enemy group 7 and sets flag 121, which keeps the boxes from coming back. The
-- start script clears 121 again as long as enemy group 7 is not beaten (flag 106).
be:sd("GENERATER", nil, -1, "START", "GENE-07")
be:FLGset(121, 1)
