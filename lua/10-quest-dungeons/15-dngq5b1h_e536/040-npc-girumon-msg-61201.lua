-- n_girumon_01n.lua
-- Trade talk of the second Guilmon (n_girumon, copy 1) on normal difficulty, started by hit_n_girumon.lua when a
-- player speaks to him. He offers a fixed weapon or board for the first thing on his list that is found: the Strange
-- Figurine (key item 11), five boards, then five weapons. If the player accepts, itemchange78.lua carries out the
-- trade; with nothing to trade he only talks.

-- 0 means nothing to trade was found. Below, g_SItemDB and g_SItemID are the table and row of the item he wants,
-- g_TItemDB and g_TItemID of the one he gives.
g_SItemDB = 0
funcOpenMessage("talk", "n_girumon", "ギルモン")
-- Wants key item 11, the Strange Figurine, which belongs to the whole party. Gives weapon 176, by its neighbours in
-- the table Mighty Talon beta.
if be:SYSctlFlagFolder("IS", 11) == 1 then
    mswk61201 = "TALKFONT02/font00/I<296>"
    funcOneMessage(mswk61201)
    mswk61202 = "TALKFONT02/font00/I<292>"
    funcOneMessage(mswk61202)
    mswk61203 = "TALKFONT02/font00/I<293>"
    funcOneMessage(mswk61203)
    g_SItemDB = "impItem"
    g_SItemID = 11
    g_TItemDB = "weapon"
    g_TItemID = 176
-- From here only player 1's folder is searched; the first match counts. Wants Bolt Board alpha (armor2 holds the
-- boards), gives Sword Cannon alpha.
elseif be:SYSctlDeviceFolder("IS", 0, "armor2", 15, 0, 0) == 1 then
    mswk61204 = "TALKFONT02/font00/I<314>"
    funcOneMessage(mswk61204)
    mswk61205 = "TALKFONT02/font00/I<315>"
    funcOneMessage(mswk61205)
    mswk61206 = "TALKFONT02/font00/I<293>"
    funcOneMessage(mswk61206)
    g_SItemDB = "armor2"
    g_SItemID = 15
    g_TItemDB = "weapon"
    g_TItemID = 205
-- Wants Ice Board alpha, gives Kamikiri Maru gamma.
elseif be:SYSctlDeviceFolder("IS", 0, "armor2", 12, 0, 0) == 1 then
    mswk61207 = "TALKFONT02/font00/I<316>"
    funcOneMessage(mswk61207)
    mswk61208 = "TALKFONT02/font00/I<317>"
    funcOneMessage(mswk61208)
    mswk61209 = "TALKFONT02/font00/I<293>"
    funcOneMessage(mswk61209)
    g_SItemDB = "armor2"
    g_SItemID = 12
    g_TItemDB = "weapon"
    g_TItemID = 77
-- Wants Fire Board alpha, gives Mighty Talon gamma.
elseif be:SYSctlDeviceFolder("IS", 0, "armor2", 9, 0, 0) == 1 then
    mswk61210 = "TALKFONT02/font00/I<318>"
    funcOneMessage(mswk61210)
    mswk61211 = "TALKFONT02/font00/I<319>"
    funcOneMessage(mswk61211)
    mswk61212 = "TALKFONT02/font00/I<293>"
    funcOneMessage(mswk61212)
    g_SItemDB = "armor2"
    g_SItemID = 9
    g_TItemDB = "weapon"
    g_TItemID = 177
-- Wants Meteor Board alpha, gives Rage Hammer alpha.
elseif be:SYSctlDeviceFolder("IS", 0, "armor2", 6, 0, 0) == 1 then
    mswk61213 = "TALKFONT02/font00/I<320>"
    funcOneMessage(mswk61213)
    mswk61214 = "TALKFONT02/font00/I<321>"
    funcOneMessage(mswk61214)
    mswk61215 = "TALKFONT02/font00/I<293>"
    funcOneMessage(mswk61215)
    g_SItemDB = "armor2"
    g_SItemID = 6
    g_TItemDB = "weapon"
    g_TItemID = 105
-- Wants Mana Board alpha, gives D Slayer gamma.
elseif be:SYSctlDeviceFolder("IS", 0, "armor2", 36, 0, 0) == 1 then
    mswk61216 = "TALKFONT02/font00/I<322>"
    funcOneMessage(mswk61216)
    mswk61217 = "TALKFONT02/font00/I<323>"
    funcOneMessage(mswk61217)
    mswk61218 = "TALKFONT02/font00/I<293>"
    funcOneMessage(mswk61218)
    g_SItemDB = "armor2"
    g_SItemID = 36
    g_TItemDB = "weapon"
    g_TItemID = 187
-- Wants Long Sword beta, gives Bone Blade alpha.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 26, 0, 0) == 1 then
    mswk61219 = "TALKFONT02/font00/I<324>"
    funcOneMessage(mswk61219)
    mswk61220 = "TALKFONT02/font00/I<305>"
    funcOneMessage(mswk61220)
    mswk61221 = "TALKFONT02/font00/I<293>"
    funcOneMessage(mswk61221)
    g_SItemDB = "weapon"
    g_SItemID = 26
    g_TItemDB = "weapon"
    g_TItemID = 125
-- Wants Dyno Tooth beta, gives Atlas Board alpha.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 51, 0, 0) == 1 then
    mswk61222 = "TALKFONT02/font00/I<325>"
    funcOneMessage(mswk61222)
    mswk61223 = "TALKFONT02/font00/I<326>"
    funcOneMessage(mswk61223)
    mswk61224 = "TALKFONT02/font00/I<293>"
    funcOneMessage(mswk61224)
    g_SItemDB = "weapon"
    g_SItemID = 51
    g_TItemDB = "armor2"
    g_TItemID = 3
-- Wants Beam Magnum beta, gives Achilles Board alpha (row 0 of armor2).
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 201, 0, 0) == 1 then
    mswk61225 = "TALKFONT02/font00/I<300>"
    funcOneMessage(mswk61225)
    mswk61226 = "TALKFONT02/font00/I<327>"
    funcOneMessage(mswk61226)
    mswk61227 = "TALKFONT02/font00/I<293>"
    funcOneMessage(mswk61227)
    g_SItemDB = "weapon"
    g_SItemID = 201
    g_TItemDB = "armor2"
    g_TItemID = 0
-- Wants Dbl Rapier gamma, gives Resist Board alpha.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 152, 0, 0) == 1 then
    mswk61228 = "TALKFONT02/font00/I<328>"
    funcOneMessage(mswk61228)
    mswk61229 = "TALKFONT02/font00/I<329>"
    funcOneMessage(mswk61229)
    mswk61230 = "TALKFONT02/font00/I<293>"
    funcOneMessage(mswk61230)
    g_SItemDB = "weapon"
    g_SItemID = 152
    g_TItemDB = "armor2"
    g_TItemID = 39
-- Wants Blaster Gun gamma, gives Resist Board alpha too.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 212, 0, 0) == 1 then
    mswk61231 = "TALKFONT02/font00/I<328>"
    funcOneMessage(mswk61231)
    mswk61232 = "TALKFONT02/font00/I<330>"
    funcOneMessage(mswk61232)
    mswk61233 = "TALKFONT02/font00/I<293>"
    funcOneMessage(mswk61233)
    g_SItemDB = "weapon"
    g_SItemID = 212
    g_TItemDB = "armor2"
    g_TItemID = 39
-- Nothing on the list was found: two pages without an offer.
else
    mswk61234 = "TALKFONT02/font00/I<310>"
    funcOneMessage(mswk61234)
    mswk61235 = "TALKFONT02/font00/I<311>"
    funcOneMessage(mswk61235)
    funcCloseMessage("talk", "n_girumon", "ギルモン")
end
-- Something was found: the player may accept or refuse the trade.
if g_SItemDB ~= 0 then
    mswk61236 = "TALKFONT02/font01/I<71>"
    mswk61237 = "TALKFONT02/font02/I<72>"
    mswk61238 = "TALKFONT02/font00/I<312>"
    mswk61239 = "TALKFONT02/font00/I<313>"
    funcChoiceMessage(mswk61236, mswk61237)
    be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
    -- Accepted: itemchange78.lua takes the wanted item, gives the offered one and sets flag 388 (the middle of the
    -- quest Trader Hall).
    be:DMcase(0)
    funcOneMessage(mswk61238)
    be:DMsetLua("itemchange78.lua")
    -- Refused: one more page and the talk ends; nothing changes hands.
    be:DMcase(1)
    funcOneMessage(mswk61239)
    funcCloseMessage("talk", "n_girumon", "ギルモン")
    be:DMswtEnd()
end
be:DMrun()
