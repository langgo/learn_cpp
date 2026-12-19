fn main() {
    let integer = 12345;
    let fraction = 1.2345f64;
    println!("width=[{integer:3}]");
    println!("rounded={fraction:.2}");
    println!("original={fraction:.4}");
    println!("zero=[{:04}] space=[{:>4}]", 26, 26);
}
