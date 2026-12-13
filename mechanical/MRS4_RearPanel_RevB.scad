
// MRS-4 Rev. B
// Rear Panel - Heavy Duty

pituus = 231.8;
korkeus = 90;
seinama = 4;

olake = 18;
olakepaksuus = 10;
pohja = 4;
kansi = 5;
paatyvara = 24;

difference() {

    union() {

        // Takaseinä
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

    // Viistot tuuletusaukot
    for (i = [0:9]) {
        translate([26+i*12, 25, -1])
            rotate([0, 0, -20])
                cube([5, 40, 6]);
    }
}
