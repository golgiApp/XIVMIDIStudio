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

    delegate bool EnumTypesProc(IntPtr module, IntPtr type, IntPtr param);
    delegate bool EnumNamesProc(IntPtr module, IntPtr type, IntPtr name, IntPtr param);
    delegate bool EnumLangsProc(IntPtr module, IntPtr type, IntPtr name, ushort lang, IntPtr param);

    [DllImport("kernel32.dll", SetLastError = true, CharSet = CharSet.Unicode)]
    static extern IntPtr LoadLibraryEx(string file, IntPtr reserved, uint flags);
    [DllImport("kernel32.dll", SetLastError = true)]
    static extern bool FreeLibrary(IntPtr module);
    [DllImport("kernel32.dll", SetLastError = true, CharSet = CharSet.Unicode)]
    static extern bool EnumResourceTypes(IntPtr module, EnumTypesProc proc, IntPtr param);
    [DllImport("kernel32.dll", SetLastError = true, CharSet = CharSet.Unicode)]
    static extern bool EnumResourceNames(IntPtr module, IntPtr type, EnumNamesProc proc, IntPtr param);
    [DllImport("kernel32.dll", SetLastError = true, CharSet = CharSet.Unicode)]
    static extern bool EnumResourceLanguages(IntPtr module, IntPtr type, IntPtr name, EnumLangsProc proc, IntPtr param);
    [DllImport("kernel32.dll", SetLastError = true, CharSet = CharSet.Unicode, EntryPoint = "FindResourceExW")]
    static extern IntPtr FindResourceEx(IntPtr module, IntPtr type, IntPtr name, ushort lang);
    [DllImport("kernel32.dll", SetLastError = true)]
    static extern uint SizeofResource(IntPtr module, IntPtr info);
    [DllImport("kernel32.dll", SetLastError = true)]
    static extern IntPtr LoadResource(IntPtr module, IntPtr info);
    [DllImport("kernel32.dll", SetLastError = true)]
    static extern IntPtr LockResource(IntPtr data);
    [DllImport("kernel32.dll", SetLastError = true, CharSet = CharSet.Unicode)]
    static extern IntPtr BeginUpdateResource(string file, bool deleteExisting);
    [DllImport("kernel32.dll", SetLastError = true, CharSet = CharSet.Unicode, EntryPoint = "UpdateResourceW")]
    static extern bool UpdateResource(IntPtr update, IntPtr type, IntPtr name, ushort lang, byte[] data, uint size);
    [DllImport("kernel32.dll", SetLastError = true)]
    static extern bool EndUpdateResource(IntPtr update, bool discard);

    // A resource type or name: an integer id or a string.
    class Key {
        public int Id; public string Name;
        public static Key From(IntPtr p) {
            if (((ulong)p.ToInt64() >> 16) == 0) return new Key { Id = p.ToInt32() };
            return new Key { Name = Marshal.PtrToStringUni(p) };
        }
        public IntPtr Alloc() { return Name == null ? (IntPtr)Id : Marshal.StringToHGlobalUni(Name); }
        public void Free(IntPtr p) { if (Name != null) Marshal.FreeHGlobal(p); }
        public override string ToString() { return Name ?? Id.ToString(); }
    }

    class Res { public Key Type; public Key Name; public ushort Lang; public byte[] Data; }

    static Exception Fail(string what) {
        int err = Marshal.GetLastWin32Error();
        return new Exception(what + " failed: " + new Win32Exception(err).Message + " (" + err + ")");
    }

    static List<Res> ReadAll(string exe) {
        var all = new List<Res>();
        IntPtr module = LoadLibraryEx(exe, IntPtr.Zero, 0x2 /* LOAD_LIBRARY_AS_DATAFILE */);
        if (module == IntPtr.Zero) throw Fail("LoadLibraryEx " + exe);
        try {
            var types = new List<Key>();
            EnumResourceTypes(module, (m, t, p) => { types.Add(Key.From(t)); return true; }, IntPtr.Zero);
            foreach (Key type in types) {
                IntPtr tp = type.Alloc();
                try {
                    var names = new List<Key>();
                    EnumResourceNames(module, tp, (m, t, n, p) => { names.Add(Key.From(n)); return true; }, IntPtr.Zero);
                    foreach (Key name in names) {
                        IntPtr np = name.Alloc();
                        try {
                            var langs = new List<ushort>();
                            EnumResourceLanguages(module, tp, np, (m, t, n, l, p) => { langs.Add(l); return true; }, IntPtr.Zero);
                            foreach (ushort lang in langs) {
                                IntPtr info = FindResourceEx(module, tp, np, lang);
                                if (info == IntPtr.Zero) throw Fail("FindResourceEx " + type + "/" + name);
                                uint size = SizeofResource(module, info);
                                byte[] data = new byte[size];
                                if (size > 0) Marshal.Copy(LockResource(LoadResource(module, info)), data, 0, (int)size);
                                all.Add(new Res { Type = type, Name = name, Lang = lang, Data = data });
                            }
                        } finally { name.Free(np); }
                    }
                } finally { type.Free(tp); }
            }
        } finally {
            FreeLibrary(module);
        }
        return all;
    }

    static void Write(IntPtr h, Res r) {
        IntPtr tp = r.Type.Alloc(), np = r.Name.Alloc();
        try {
            if (!UpdateResource(h, tp, np, r.Lang, r.Data, (uint)r.Data.Length))
                throw Fail("UpdateResource " + r.Type + "/" + r.Name + "/" + r.Lang);
        } finally { r.Type.Free(tp); r.Name.Free(np); }
    }

    public static string Apply(string exe, string ico) {
        byte[] icoBytes = File.ReadAllBytes(ico);
        int count = BitConverter.ToUInt16(icoBytes, 4);
        if (BitConverter.ToUInt16(icoBytes, 2) != 1 || count == 0) throw new InvalidDataException("Not an .ico file: " + ico);

        List<Res> all = ReadAll(exe);
        var keep = new List<Res>();
        int dropped = 0;
        foreach (Res r in all) {
            if (r.Type.Name == null && (r.Type.Id == RT_ICON || r.Type.Id == RT_GROUP_ICON)) dropped++;
            else keep.Add(r);
        }

        // Our images become icons 1..count, with one IDI_ICON1 group pointing at them.
        var group = new MemoryStream();
        var w = new BinaryWriter(group);
        w.Write((ushort)0); w.Write((ushort)1); w.Write((ushort)count);
        for (int i = 0; i < count; i++) {
            int e = 6 + 16 * i;
            int bytes = BitConverter.ToInt32(icoBytes, e + 8);
            int offset = BitConverter.ToInt32(icoBytes, e + 12);
            byte[] image = new byte[bytes];
            Array.Copy(icoBytes, offset, image, 0, bytes);
            keep.Add(new Res { Type = new Key { Id = RT_ICON }, Name = new Key { Id = i + 1 }, Lang = LANG_EN_US, Data = image });
            w.Write(icoBytes, e, 12);       // width, height, colours, reserved, planes, bit count, bytes
            w.Write((ushort)(i + 1));       // icon id
        }
        w.Flush();
        keep.Add(new Res { Type = new Key { Id = RT_GROUP_ICON }, Name = new Key { Name = "IDI_ICON1" }, Lang = LANG_EN_US, Data = group.ToArray() });

        // Rewrite the resource section: everything we kept, plus our icon.
        IntPtr h = BeginUpdateResource(exe, true);
        if (h == IntPtr.Zero) throw Fail("BeginUpdateResource " + exe);
        bool done = false;
        try {
            foreach (Res r in keep) Write(h, r);
            done = true;
        } finally {
            if (!EndUpdateResource(h, !done) && done) throw Fail("EndUpdateResource " + exe);
        }
        return "Replaced " + dropped + " stock icon resources with " + count + " icon images; kept " + (keep.Count - count - 1) + " other resources.";
    }
}
'@

[InstallerIcon]::Apply((Resolve-Path $Exe).Path, (Resolve-Path $Ico).Path)
