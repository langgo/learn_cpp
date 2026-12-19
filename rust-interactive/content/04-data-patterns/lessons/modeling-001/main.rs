struct Player {
    name: String,
    points: u32,
}
fn main() {
    let name = String::from("Lin");
    let points = 8;
    let player = Player { points, name };
    println!("{} {}", player.name, player.points);
}
