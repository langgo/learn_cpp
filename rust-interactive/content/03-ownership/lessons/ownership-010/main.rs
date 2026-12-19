fn main() {
    {
        let local = String::from("inside");
        println!("local={}", local);
    }
    println!("outside");
}
