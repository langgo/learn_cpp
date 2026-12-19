fn trimmed(s: &str) -> &str {
    s.trim()
}

fn transform_text(f: impl Fn(&str) -> &str, input: &str) -> String {
    f(input).to_string()
}

fn pick_outer<'a>(f: impl Fn(&str) -> &'a str, input: &str) -> String {
    f(input).to_string()
}

fn main() {
    println!("fn_item={}", transform_text(trimmed, "  alpha  "));
    println!("inline={}", transform_text(|s| s.trim(), "  beta  "));
    let tag = String::from("report");
    println!("outer={}", pick_outer(|_s| tag.as_str(), "ignored"));
}
