
// MRS-4 Rev. B
// Front Panel - Heavy Duty
// Alvajarvi Engineering 2026

pituus = 231.4;
korkeus = 90;
seinama = 4;
kaiverrus = 0.6;

olake = 18;
olakepaksuus = 10;
pohja = 4;
kansi = 5;
paatyvara = 24;

difference() {

    union() {

        // Etuseinä
        cube([pituus, korkeus, seinama]);

        // Pohjan kiinnitysolake
        translate([paatyvara, pohja, seinama-0.1])
            cube([
                pituus-2*paatyvara,
                olakepaksuus,
                olake+0.1
            ]);

        // Kannen kiinnitysolake
        translate([
            paatyvara,
            korkeus-kansi-olakepaksuus,
            seinama-0.1
        ])
            cube([
                pituus-2*paatyvara,
                olakepaksuus,
                olake+0.1
            ]);
    }

    // Tuotetunnus
    translate([18, 27, -0.1])
        mirror([1, 0, 0])
            linear_extrude(kaiverrus + 0.1)
                text("MRS-4", size=8,
                     halign="right");

    // Mallimerkintä
    translate([18, 17, -0.1])
        mirror([1, 0, 0])
            linear_extrude(kaiverrus + 0.1)
                text("INDUSTRIEAUSFÜHRUNG", size=4.5,
                     halign="right");

    // Valmistuspaikka
    translate([18, 9, -0.1])
        mirror([1, 0, 0])
            linear_extrude(kaiverrus + 0.1)
                text("ALVAJÄRVI - FINLAND - 2026", size=4,
                     halign="right");
}
