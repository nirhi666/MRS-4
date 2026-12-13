
// MRS-4 Rev. B
// Base Panel - Heavy Duty

leveys = 231.4;
syvyys = 171.4;
paksuus = 4;

vahvike = 5;
jalan_halkaisija = 24;
reunaetaisyys = 32;

$fn = 64;

union() {

    // Pohjalevy
    cube([leveys, syvyys, paksuus]);

    // Kumijalkojen kiinnitysvahvikkeet
    for (x = [reunaetaisyys,
              leveys-reunaetaisyys]) {

        for (y = [reunaetaisyys,
                  syvyys-reunaetaisyys]) {

            translate([x, y, paksuus-0.1])
                cylinder(
                    h = vahvike+0.1,
                    d = jalan_halkaisija
                );
        }
    }
}
