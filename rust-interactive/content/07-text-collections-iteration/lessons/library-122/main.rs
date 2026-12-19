fn main() {
    let s = "##name##";
    println!("strip_prefix={:?}", s.strip_prefix("##"));
    println!("strip_prefix_twice={:?}", s.strip_prefix("##").and_then(|r| r.strip_prefix("##")));
    println!("trim_start={:?}", s.trim_start_matches('#'));
    println!("strip_suffix={:?}", s.strip_suffix("##"));
    println!("trim_end={:?}", s.trim_end_matches('#'));
}
