-- n_digilff_03.lua
-- Talk with the lobby's Digi-Elf who explains HP and MP: shows her greeting, then the scene goes on with the script
-- bML02012.lua.
if 1 == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "ＨＰ＆ＭＰスタッフ")
        mswk10051 = "TALKFONT02/font00/I<403>"
        funcOneMessage(mswk10051)
        be:DMsetLua("bML02012.lua")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
