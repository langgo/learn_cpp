struct Metres(i32);
struct Seconds(i32);
struct Ready;
fn show_distance(value: Metres) { println!("{} m", value.0); }
fn announce(_state: Ready) { println!("ready"); }
fn main() {
    let duration = Seconds(7);
    println!("{} s", duration.0);
    let distance = Metres(7);
    show_distance(distance);
    announce(Ready);
}
