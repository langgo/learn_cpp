fn show(label: Option<&str>) { println!("label={}", label.unwrap_or("none")); }
fn main() {
    let label = Some(String::from("north"));
    let view: Option<&str> = label.as_deref();
    show(view);
    println!("owned={label:?}");
    let absent: Option<String> = None;
    show(absent.as_deref());
}
