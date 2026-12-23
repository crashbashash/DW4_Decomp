-- matc01.lua
-- Pad for the Gate Disk in this stage: when a player enters or leaves its area, calls the shared gate helper, but
-- only while the script variable g_security is 1, which means that the pad is switched on. The pad is switched on
-- when enemy group 1 is finished (gene01.lua, flag 114).
if g_security == 1 then
    -- The first value is this stage's name. What the 1 and the 0 stand for is not known from here; the helper is in
    -- func.lua.
    funcSecurityGate("dng307b2", 1, 0)
end
