-- matg06.lua
-- Remembers in the variable g_matg06 that a player has been in this area; the area that starts enemy groups 7 and 8
-- starts group 8 only once this is set.
if be:MATisPlayer() == 1 then
    g_matg06 = 1
end
