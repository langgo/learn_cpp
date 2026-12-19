fn main() {
    let result: Result<i32, String> = Err(String::from("timeout"));
    let mut logs = 0;
    let kept = result.inspect_err(|error| {
        logs += 1;
        println!("error={error}");
    });
    println!("kept={kept:?}; logs={logs}");
}
