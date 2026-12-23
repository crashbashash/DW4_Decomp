-- matg05.lua
-- Runs when a player enters or leaves this area. Entering takes away enemy groups 5 and 10 and starts groups 7 and 8,
-- each only until it has been finished once; group 8 also needs a player to have been in the area of matg06.lua. With
-- nobody inside, both groups make no more enemies.
if be:MATisPlayer() == 1 then
    -- STOPREVERS takes the living enemies away and counts them as still to come. Groups 5 and 10 belong to the areas
    -- of matg03 and matg08.
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-05")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-10")
    -- Flag 129: group 7 is finished, and door 2 is open.
    if be:FLGisOn(129) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-07", 1)
    end
    -- Flag 130: group 8 is finished. g_matg06 is set by matg06.lua once a player has been in that area during this
    -- visit.
    if be:FLGisOn(130) ~= 1 and g_matg06 == 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-08", 1)
    end
else
    -- Nobody is left inside: no new enemies, but those already there stay.
    be:sd("GENERATER", nil, -1, "STOP", "GENE-07", 1)
    be:sd("GENERATER", nil, -1, "STOP", "GENE-08", 1)
end
