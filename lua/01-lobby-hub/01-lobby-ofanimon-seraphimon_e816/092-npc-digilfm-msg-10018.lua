-- n_digilfm_09.lua
-- Talk with the lobby's Digi-Elf who is the staff member for the battle system: shows a greeting, then the scene goes
-- on with the script bML02068.lua.
if 1 == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "バトルシステム・スタッフ")
        mswk10018 = "TALKFONT02/font00/I<428>"
        funcOneMessage(mswk10018)
        be:DMsetLua("bML02068.lua")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
