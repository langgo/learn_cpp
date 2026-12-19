const PATH: &str = "template.txt";
const TEMPLATE: &str = include_str!("template.txt");

fn main() {
    let joined = concat!("template", ".txt");
    println!("path_ok={}", PATH == joined);
    println!("embedded={}", TEMPLATE.trim_end());
    println!("joined={}", include_str!(concat!("template", ".txt")).trim_end());
}
