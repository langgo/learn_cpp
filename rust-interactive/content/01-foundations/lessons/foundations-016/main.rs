fn main() {
    let large = 1.25e2f64;
    let small = -125e-2f32;
    println!("{large} {small}");

    let magnitude: f32 = small.abs();
    println!("magnitude={magnitude}");
}
