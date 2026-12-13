
// MRS-4 Rev. B
// Modular Housing Assembly
// Alvajarvi Engineering 2026

leveys = 240;
syvyys = 180;
korkeus = 90;
seinama = 4;
valys = 0.3;

// Vasen sivuseina
color("DimGray")
    translate([0, 0, 0])
        rotate([90, 0, 90])
            import("MRS4_SidePanel_RevB.stl");

// Oikea sivuseina
color("DimGray")
    translate([leveys, syvyys, 0])
        rotate([90, 0, -90])
            import("MRS4_SidePanel_RevB.stl");

// Etuseina
color("SlateGray")
    translate([leveys-seinama-valys, 0, 0])
        rotate([90, 0, 180])
            import("MRS4_FrontPanel_RevB.stl");

// Takaseina
color("SlateGray")
    translate([seinama+valys, syvyys, 0])
        rotate([90, 0, 0])
            import("MRS4_RearPanel_RevB.stl");

// Pohjalevy - ennallaan
color("DarkGray")
    translate([seinama+valys, seinama+valys, 0])
        import("MRS4_BasePanel_RevB.stl");
// Kansi
color("Silver")
    translate([0, 0, 85])
        import("MRS4_LidPanel_RevB.stl");
        
