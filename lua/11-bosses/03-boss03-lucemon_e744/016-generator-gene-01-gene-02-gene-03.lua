-- en2_f_luce.lua
-- Called by a sequence of Lucemon during the boss fight: restarts enemy group 1, 2 or 3, depending on the call name
-- (en1, en2 or en3).
if be:MDLisCallName("en1") == 1 then
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-01")
elseif be:MDLisCallName("en2") == 1 then
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-02", 0)
elseif be:MDLisCallName("en3") == 1 then
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-03", 0)
end
