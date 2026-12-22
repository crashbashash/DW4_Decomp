-- matg09.lua
-- When a player is in the area, stops groups 9 and 12 and takes their living enemies away, then starts enemy group
-- 10, or group 11 once group 10 is finished (flag 129). Nothing more comes when group 11 is finished too (flag 130).
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-09")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-12")
    if be:FLGisOn(129) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-10", 1)
    elseif be:FLGisOn(130) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-11", 1)
    end
end
