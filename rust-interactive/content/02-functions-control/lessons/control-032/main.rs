fn main() {
    let item = 9;
    for item in [1, 2] {
        println!("inside={}", item);
    }
    println!("outside={}", item);
}
