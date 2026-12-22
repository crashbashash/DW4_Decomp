-- matc02.lua
-- Runs when a player enters or leaves the MP healing place of this floor: hands over to the shared healing helper,
-- which is told to restore MP and which healing effect to use.
funcHealGate("MP", "g_dmphealeffect", 0)
