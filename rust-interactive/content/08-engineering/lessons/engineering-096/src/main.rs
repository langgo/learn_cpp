fn main() {
    let name = shared::shared_name();
    println!("helper={name}");
    println!("macro={}", mac::make_name!("report"));
}
