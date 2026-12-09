# Replace every icon in a QtIFW installer template (installerbase.exe) with
# the given .ico file.
#
# binarycreator adds the application icon next to the template's own stock
# icon, and Explorer shows the stock one. Building from a template that only
# carries our icon makes Install.exe and the maintenance tool show it.
#
# Usage: set-installer-icon.ps1 -Exe <installerbase copy> -Ico <icon.ico>
param(
    [Parameter(Mandatory = $true)][string]$Exe,
    [Parameter(Mandatory = $true)][string]$Ico
)
$ErrorActionPreference = 'Stop'

Add-Type -TypeDefinition @'
using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.IO;
using System.Runtime.InteropServices;

public static class InstallerIcon {
    const int RT_ICON = 3;
    const int RT_GROUP_ICON = 14;
    const ushort LANG_EN_US = 1033;

    delegate bool EnumNamesProc(IntPtr module, IntPtr type, IntPtr name, IntPtr param);
    delegate bool EnumLangsProc(IntPtr module, IntPtr type, IntPtr name, ushort lang, IntPtr param);

    [DllImport("kernel32.dll", SetLastError = true, CharSet = CharSet.Unicode)]
    static extern IntPtr LoadLibraryEx(string file, IntPtr reserved, uint flags);
    [DllImport("kernel32.dll", SetLastError = true)]
    static extern bool FreeLibrary(IntPtr module);
    [DllImport("kernel32.dll", SetLastError = true)]
    static extern bool EnumResourceNames(IntPtr module, IntPtr type, EnumNamesProc proc, IntPtr param);
    [DllImport("kernel32.dll", SetLastError = true)]
    static extern bool EnumResourceLanguages(IntPtr module, IntPtr type, IntPtr name, EnumLangsProc proc, IntPtr param);
    [DllImport("kernel32.dll", SetLastError = true, CharSet = CharSet.Unicode)]
    static extern IntPtr BeginUpdateResource(string file, bool deleteExisting);
    [DllImport("kernel32.dll", SetLastError = true, CharSet = CharSet.Unicode, EntryPoint = "UpdateResourceW")]
    static extern bool UpdateResourceById(IntPtr update, IntPtr type, IntPtr name, ushort lang, byte[] data, uint size);
    [DllImport("kernel32.dll", SetLastError = true, CharSet = CharSet.Unicode, EntryPoint = "UpdateResourceW")]
    static extern bool UpdateResourceByName(IntPtr update, IntPtr type, string name, ushort lang, byte[] data, uint size);
    [DllImport("kernel32.dll", SetLastError = true)]
    static extern bool EndUpdateResource(IntPtr update, bool discard);

    class Entry { public int Type; public int Id; public string Name; public ushort Lang; }

    static bool IsIntResource(IntPtr p) { return ((ulong)p.ToInt64() >> 16) == 0; }

    static List<Entry> ListIcons(string exe) {
        var found = new List<Entry>();
        IntPtr module = LoadLibraryEx(exe, IntPtr.Zero, 0x2 /* LOAD_LIBRARY_AS_DATAFILE */);
        if (module == IntPtr.Zero) throw new Win32Exception(Marshal.GetLastWin32Error(), "LoadLibraryEx " + exe);
        try {
            foreach (int type in new[] { RT_ICON, RT_GROUP_ICON }) {
                EnumResourceNames(module, (IntPtr)type, (m, t, name, p) => {
                    int id = IsIntResource(name) ? name.ToInt32() : -1;
                    string named = IsIntResource(name) ? null : Marshal.PtrToStringUni(name);
                    EnumResourceLanguages(m, t, name, (m2, t2, n2, lang, p2) => {
                        found.Add(new Entry { Type = type, Id = id, Name = named, Lang = lang });
                        return true;
                    }, IntPtr.Zero);
                    return true;
                }, IntPtr.Zero);
            }
        } finally {
            FreeLibrary(module);
        }
        return found;
    }

    static void Update(IntPtr h, int type, int id, string name, ushort lang, byte[] data) {
        uint size = data == null ? 0u : (uint)data.Length;
        bool ok = name != null
            ? UpdateResourceByName(h, (IntPtr)type, name, lang, data, size)
            : UpdateResourceById(h, (IntPtr)type, (IntPtr)id, lang, data, size);
        if (!ok) throw new Win32Exception(Marshal.GetLastWin32Error(), "UpdateResource type " + type);
    }

    public static string Apply(string exe, string ico) {
        byte[] icoBytes = File.ReadAllBytes(ico);
        int count = BitConverter.ToUInt16(icoBytes, 4);
        if (BitConverter.ToUInt16(icoBytes, 2) != 1 || count == 0) throw new InvalidDataException("Not an .ico file: " + ico);

        List<Entry> old = ListIcons(exe);

        IntPtr h = BeginUpdateResource(exe, false);
        if (h == IntPtr.Zero) throw new Win32Exception(Marshal.GetLastWin32Error(), "BeginUpdateResource " + exe);
        bool done = false;
        try {
            // Remove every stock icon image and icon group, whatever its language.
            foreach (Entry e in old) Update(h, e.Type, e.Id, e.Name, e.Lang, null);

            // Add our images as icons 1..count and one IDI_ICON1 group pointing at them.
            var group = new MemoryStream();
            var w = new BinaryWriter(group);
            w.Write((ushort)0); w.Write((ushort)1); w.Write((ushort)count);
            for (int i = 0; i < count; i++) {
                int e = 6 + 16 * i;
                int bytes = BitConverter.ToInt32(icoBytes, e + 8);
                int offset = BitConverter.ToInt32(icoBytes, e + 12);
                byte[] image = new byte[bytes];
                Array.Copy(icoBytes, offset, image, 0, bytes);
                Update(h, RT_ICON, i + 1, null, LANG_EN_US, image);
                w.Write(icoBytes, e, 12);       // width, height, colours, reserved, planes, bit count, bytes
                w.Write((ushort)(i + 1));       // icon id
            }
            w.Flush();
            Update(h, RT_GROUP_ICON, 0, "IDI_ICON1", LANG_EN_US, group.ToArray());
            done = true;
        } finally {
            if (!EndUpdateResource(h, !done) && done)
                throw new Win32Exception(Marshal.GetLastWin32Error(), "EndUpdateResource " + exe);
        }
        return "Removed " + old.Count + " stock icon resources; added " + count + " icon images.";
    }
}
'@

[InstallerIcon]::Apply((Resolve-Path $Exe).Path, (Resolve-Path $Ico).Path)
