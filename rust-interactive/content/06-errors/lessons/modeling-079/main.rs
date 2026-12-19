fn main() {
    let loaded: Result<u32, String> = Err(String::from("offline"));
    let value = loaded.unwrap_or_else(|err| {
        println!("err={err}");
        0
    });
    println!("value={value}");
    let missing: Option<String> = None;
    println!("opt={}", missing.unwrap_or_else(|| String::from("fallback")));
    let present: Option<String> = Some(String::from("ready"));
    println!("kept={}", present.unwrap_or_else(|| String::from("fallback")));
}
