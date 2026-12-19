fn main() {
    let mut visited = 0;
    let found = 'search: loop {
        visited += 1;
        loop {
            if visited == 2 {
                break 'search visited * 10;
            }
            break;
        }
    };
    println!("found={} visited={}", found, visited);
}
