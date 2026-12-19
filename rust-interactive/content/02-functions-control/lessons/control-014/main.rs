fn main() {
    let enabled = true;
    let result = if enabled {
        println!("enabled");
    };
    println!("result={:?}", result);
}
