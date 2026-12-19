mod fixture;
use std::io;
fn demo(root:&std::path::Path) -> std::io::Result<()> {
    use std::fs;

    fs::write(root.join("published.txt"), b"old")?;
    fs::hard_link(root.join("published.txt"), root.join("published-alias.txt"))?;
    fs::write(root.join("published-alias.txt"), b"updated")?;
    println!("shared path={}", fs::read_to_string(root.join("published.txt"))?);

    let occupied = fs::hard_link(root.join("published.txt"), root.join("published-alias.txt")).unwrap_err();
    println!("link exists={:?}", occupied.kind());
    fs::remove_file(root.join("published.txt"))?;
    println!("remaining alias={}", fs::read_to_string(root.join("published-alias.txt"))?);
    Ok(())
}
fn main()->io::Result<()>{fixture::run(demo)}
