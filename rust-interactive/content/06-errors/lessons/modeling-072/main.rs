fn describe(v: Option<Option<&str>>) -> &'static str {
    match v {
        None => "no record",
        Some(None) => "record without value",
        Some(Some(_)) => "record with value",
    }
}
fn main() {
    let missing: Option<Option<&str>> = None;
    let empty: Option<Option<&str>> = Some(None);
    let present: Option<Option<&str>> = Some(Some("x"));
    println!("{} {} {}", describe(missing), describe(empty), describe(present));
    println!("{:?} {:?}", missing.flatten(), empty.flatten());
    println!("outer_some={} {}", missing.is_some(), empty.is_some());
}
