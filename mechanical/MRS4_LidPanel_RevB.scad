// MRS-4 Rev. B
// Lid Panel - Heavy Duty
// Alvajarvi Engineering 2026

leveys = 240;
syvyys = 180;
seinama = 4;
valys = 0.3;
paksuus = 5;

reunavara = seinama + valys;

difference() {

    union() {

        // Upotettava kansilevy
        translate([reunavara, reunavara, 0])
            cube([
                leveys - 2*reunavara,
                syvyys - 2*reunavara,
                paksuus
            ]);

        // Jaykisterivat
        for (y = [35, 95]) {
            translate([25, y, -6])
                cube([190, 4, 6.2]);
        }

        // Nayton kiinnityskorokkeet
        for (x = [101, 139]) {
            for (y = [119.5, 140.5]) {
                translate([x, y, -2])
                    cylinder(h = 2.2, d = 6, $fn = 60);
            }
        }
    }

    // Painikerei'at
    for (x = [45, 95, 145, 195]) {
        translate([x, 65, -1])
            cylinder(
                h = paksuus + 2,
                d = 25.5,
                $fn = 100
            );
    }

    // Nayttoaukko
    translate([103.75, 122.75, -1])
        cube([32.5, 14.5, paksuus + 2]);

    // Nayton M2-ruuvien esireiat
    for (x = [101, 139]) {
        for (y = [119.5, 140.5]) {
            translate([x, y, -3])
                cylinder(h = 3.5, d = 1.7, $fn = 40);
        }
    }

    // Nayton johtoliittimen syvennys
    translate([136.15, 123, -0.1])
        cube([25, 14, 3.1]);

    // Kannen M3-kiinnitysreiat
    for (x = [13, 227]) {
        for (y = [40, 140]) {
            translate([x, y, -1])
                cylinder(
                    h = paksuus + 2,
                    d = 3.2,
                    $fn = 60
                );
        }
    }
}