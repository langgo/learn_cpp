enum Reading { Value(u32), Missing }
fn second() -> Reading { println!("second called"); Reading::Missing }
fn main() {
    let first = Reading::Value(4);
    if let Reading::Value(value) = first && let Reading::Value(extra) = second() {
        println!("both={}", value + extra);
    } else { println!("skipped"); }
    let missing = Reading::Missing;
    if let Reading::Value(value) = missing && let Reading::Value(extra) = second() {
        println!("both={}", value + extra);
    } else { println!("first missing"); }
    let enabled = true;
    let fallback_allowed = false;
    if let Reading::Value(value) = first && (enabled || fallback_allowed) { println!("boolean_or={value}"); }
}
