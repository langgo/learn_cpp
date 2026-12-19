fn main() {
    let enabled = true;
    let label = match enabled {
        true => "on",
        false => "off",
    };
    println!("label={}", label);
}
