type Meters = u32;
type Seconds = u32;
fn distance(value: Meters) -> Meters { value }
fn main() {
    let time: Seconds = 8;
    let length: Meters = distance(time);
    println!("{}", length);
}
