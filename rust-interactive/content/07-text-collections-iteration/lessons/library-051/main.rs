fn main() {
    let output: Vec<i32> = (1..).map(|value| {
        println!("visit={value}");
        value * 10
    }).take(3).collect();
    println!("output={output:?}");
}
