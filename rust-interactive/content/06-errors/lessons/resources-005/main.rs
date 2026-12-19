fn main() {
    let result: Result<String, &str> = Ok(String::from("saved"));
    let mut seen = 0;
    let kept = result.inspect(|value| {
        seen += 1;
        println!("observed={value}");
    });
    println!("kept={kept:?}; seen={seen}");
}
