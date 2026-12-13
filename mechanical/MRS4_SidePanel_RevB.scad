
// MRS-4 Rev. B
// Side Panel - Heavy Duty

pituus = 180;
korkeus = 90;
seinama = 4;

olake = 18;
olakepaksuus = 10;
pohja = 4;
kansi = 5;
paatyvara = 20;

difference() {

    union() {

        // Sivuseinä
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

        // Nurkkakiinnikkeet
        for (x = [4, pituus-24]) {
            for (y = [17, 53]) {
                translate([x, y, seinama-0.1])
                    cube([20, 20, 20.1]);
            }
        }

    } // Union päättyy tähän

    // Tuuletusaukot
    for (i = [0:9]) {
        translate([29+i*11.5, 25, -1])
            rotate([0, 0, -20])
                cube([5, 40, 6]);
    }
}
