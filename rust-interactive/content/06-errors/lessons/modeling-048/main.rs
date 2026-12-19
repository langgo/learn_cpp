fn operation() -> Result<(), &'static str> {
    println!("attempt");
    Err("not saved")
}

fn main() {
    let _ = operation();
    println!("continue");

}
