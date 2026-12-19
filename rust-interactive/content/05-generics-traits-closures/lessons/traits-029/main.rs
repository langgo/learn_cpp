trait North { fn name(&self) -> &str; }
trait South { fn name(&self) -> &str; }
struct Station;
impl Station { fn name(&self) -> &str { "local" } }
impl North for Station { fn name(&self) -> &str { "north" } }
impl South for Station { fn name(&self) -> &str { "south" } }
fn main() {
    let station = Station;
    let _north_label = North::name(&station);
    println!("{}", station.name());
    println!("{}", <Station as North>::name(&station));
    println!("{}", <Station as South>::name(&station));
}
