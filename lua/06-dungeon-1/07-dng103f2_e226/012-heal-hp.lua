-- matc03.lua
-- Runs when a player enters or leaves the HP healing place of this floor: hands over to the shared healing helper,
-- which is told to restore HP and which healing effect to use.
funcHealGate("HP", "g_dhphealeffect", 0)
