-- gbox02.lua
-- When box group 2 is finished, enemy group 4 comes and flag 152 is set. The stage start clears the flag again if
-- group 4 has not been beaten (flag 136).
be:sd("GENERATER", nil, -1, "START", "GENE-04")
be:FLGset(152, 1)
