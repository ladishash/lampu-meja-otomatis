import { Badge } from "@/components/ui/badge"
import { buttonVariants } from "@/components/ui/button"
import {
  Card,
  CardContent,
  CardDescription,
  CardHeader,
  CardTitle,
} from "@/components/ui/card"
import { Separator } from "@/components/ui/separator"
import { Tabs, TabsContent, TabsList, TabsTrigger } from "@/components/ui/tabs"

const base = process.env.NEXT_PUBLIC_BASE_PATH ?? ""
const repo = "https://github.com/ladishash/lampu-meja-otomatis"

const designs = [
  {
    id: "pcb",
    label: "Layout PCB berlubang",
    title: "Layout PCB berlubang 38×80",
    desc: "Tata letak komponen dan jalur solder pada perfboard, langkah demi langkah.",
    src: `${base}/designs/pcb-layout.html`,
  },
  {
    id: "maket",
    label: "Model 3D meja",
    title: "Model 3D maket meja",
    desc: "Model rancangan: posisi LED strip, sensor, dan kotak kontrol pada meja.",
    src: `${base}/designs/desk-3d-model.html`,
  },
]

const files = [
  ["Firmware (Arduino/AVR)", "firmware/lampu_meja_otomatis/lampu_meja_otomatis.ino"],
  ["Skematik KiCad", "hardware/kicad/mikom_desk_lamp.kicad_sch"],
  ["Diagram blok", "hardware/diagrams/block_diagram.drawio"],
  ["Flowchart", "hardware/diagrams/flowchart.drawio"],
]

export default function Page() {
  return (
    <main className="mx-auto flex min-h-svh max-w-6xl flex-col gap-8 p-6 md:p-10">
      <header className="flex flex-col gap-3">
        <div className="flex flex-wrap gap-2">
          <Badge variant="secondary">ATmega328P</Badge>
          <Badge variant="secondary">LDR + potensiometer</Badge>
          <Badge variant="secondary">Tugas Besar Dasar-Dasar Mikrokomputer 2026</Badge>
        </div>
        <h1 className="text-3xl font-semibold tracking-tight">
          Lampu Meja LED Strip Otomatis
        </h1>
        <p className="max-w-2xl text-muted-foreground">
          File desain dan kode sumber lampu meja yang menyala otomatis
          berdasarkan intensitas cahaya ruangan, dengan ambang yang diatur lewat potensiometer.
        </p>
        <div>
          <a className={buttonVariants()} href={repo}>
            Lihat repositori GitHub
          </a>
        </div>
      </header>

      <Separator />

      <Tabs defaultValue="pcb" className="flex flex-col gap-4">
        <TabsList>
          {designs.map((d) => (
            <TabsTrigger key={d.id} value={d.id}>
              {d.label}
            </TabsTrigger>
          ))}
        </TabsList>
        {designs.map((d) => (
          <TabsContent key={d.id} value={d.id}>
            <Card>
              <CardHeader>
                <CardTitle>{d.title}</CardTitle>
                <CardDescription>
                  {d.desc}{" "}
                  <a className="underline" href={d.src} target="_blank" rel="noreferrer">
                    Buka layar penuh
                  </a>
                </CardDescription>
              </CardHeader>
              <CardContent>
                <iframe
                  src={d.src}
                  title={d.title}
                  className="h-[75vh] w-full rounded-md border"
                />
              </CardContent>
            </Card>
          </TabsContent>
        ))}
      </Tabs>

      <Card>
        <CardHeader>
          <CardTitle>File lain di repositori</CardTitle>
        </CardHeader>
        <CardContent>
          <ul className="flex flex-col gap-2 text-sm">
            {files.map(([name, path]) => (
              <li key={path}>
                <a className="underline" href={`${repo}/blob/main/${path}`}>
                  {name}
                </a>{" "}
                <span className="font-mono text-xs text-muted-foreground">{path}</span>
              </li>
            ))}
          </ul>
        </CardContent>
      </Card>
    </main>
  )
}
