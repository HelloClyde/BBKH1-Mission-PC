"""Tk desktop UI: explicit edits, original item names, atomic save and backups."""
import argparse
import json
from pathlib import Path
import sys
import tkinter as tk
from tkinter import ttk, filedialog, messagebox
from .catalog import load_catalog, item_name, SLOT_NAMES
from .model import SaveDocument, FIELDS, MAX_LEVEL

BACKGROUND = '#211b16'
PANEL = '#312820'
GOLD = '#e4bf72'
TEXT = '#f4e8d0'


class Editor:
    """Keep unsaved edits separate from the original file until the user explicitly saves."""

    def __init__(self, root, path=None):
        self.root = root; self.document = None; self.slot = None; self.dirty = False
        self.catalog = load_catalog(); self.slot_numbers = []
        self.variables = {field.key: tk.StringVar() for field in FIELDS}
        root.title('使命 HD · 存档修改器')
        root.geometry('1120x790'); root.minsize(980, 720); root.configure(bg=BACKGROUND)
        root.protocol('WM_DELETE_WINDOW', self.close)
        self.configure_styles()
        header = ttk.Frame(root, padding=(24, 18)); header.pack(fill='x')
        ttk.Label(header, text='使命 HD', style='Title.TLabel').pack(side='left')
        ttk.Label(header, text='  /  存档修改器', style='Subtitle.TLabel').pack(side='left')
        ttk.Button(header, text='打开存档', command=self.open_file).pack(side='right', padx=4)
        ttk.Button(header, text='另存为…', command=lambda: self.save(True)).pack(side='right', padx=4)
        ttk.Button(header, text='保存并备份', command=self.save, style='Accent.TButton').pack(side='right', padx=4)
        selection = ttk.Frame(root, padding=(24, 0, 24, 12)); selection.pack(fill='x')
        self.path_text = tk.StringVar(value='打开 lyxz*.lysav 开始编辑；保存前请先退出游戏。')
        ttk.Label(selection, textvariable=self.path_text).pack(anchor='w')
        row = ttk.Frame(selection); row.pack(fill='x', pady=(10, 0))
        ttk.Label(row, text='角色').pack(side='left')
        self.actor_box = ttk.Combobox(row, state='readonly', width=34)
        self.actor_box.pack(side='left', padx=12); self.actor_box.bind('<<ComboboxSelected>>', self.select_actor)
        self.summary = tk.StringVar(value='支持一键满级 99；任务和剧情进度保留。')
        ttk.Label(row, textvariable=self.summary).pack(side='left')
        self.max_level_button = ttk.Button(row, text='一键满级（99级）', command=self.maximize_level, style='Accent.TButton', state='disabled')
        self.max_level_button.pack(side='right')
        self.tabs = ttk.Notebook(root); self.tabs.pack(fill='both', expand=True, padx=24, pady=(0, 10))
        self.attributes = ttk.Frame(self.tabs, padding=18)
        self.items = ttk.Frame(self.tabs, padding=18)
        self.equipped = ttk.Frame(self.tabs, padding=18)
        self.tabs.add(self.attributes, text='  角色属性  ')
        self.tabs.add(self.items, text='  武器与背包  ')
        self.tabs.add(self.equipped, text='  当前装备  ')
        self.make_attributes(); self.make_items(); self.make_equipped()
        self.status = tk.StringVar(value='本地编辑，不联网。覆盖保存会自动生成原档备份。')
        ttk.Label(root, textvariable=self.status, padding=(24, 10), style='Status.TLabel').pack(fill='x')
        for variable in self.variables.values(): variable.trace_add('write', self.mark_dirty)
        if path: self.load(path)

    def configure_styles(self):
        """Use the game's dark brown, antique gold and ivory palette with readable desktop controls."""
        style = ttk.Style(self.root); style.theme_use('clam')
        style.configure('.', font=('Microsoft YaHei UI', 10), background=BACKGROUND, foreground=TEXT)
        style.configure('TFrame', background=BACKGROUND)
        style.configure('Title.TLabel', font=('Microsoft YaHei UI', 23, 'bold'), foreground=GOLD)
        style.configure('Subtitle.TLabel', font=('Microsoft YaHei UI', 15), foreground=GOLD)
        style.configure('TButton', padding=(13, 7), background=PANEL, bordercolor='#755a32')
        style.map('TButton', background=[('active', '#5c4628')])
        style.configure('Accent.TButton', foreground=BACKGROUND, background=GOLD)
        style.map('Accent.TButton', background=[('active', '#f2d699')])
        style.configure('TEntry', fieldbackground='#17130f', insertcolor=TEXT, bordercolor='#80613a', padding=5)
        style.configure('TCombobox', fieldbackground=PANEL, arrowcolor=GOLD, padding=5)
        style.map('TCombobox', fieldbackground=[('readonly', PANEL)], foreground=[('readonly', TEXT)])
        style.configure('TNotebook', background=BACKGROUND, borderwidth=0)
        style.configure('TNotebook.Tab', padding=(14, 9), background=PANEL)
        style.map('TNotebook.Tab', background=[('selected', '#614a2d')], foreground=[('selected', '#fff2ce')])
        style.configure('Treeview', background='#201a15', fieldbackground='#201a15', foreground=TEXT, rowheight=28, bordercolor='#715635')
        style.configure('Treeview.Heading', background=PANEL, foreground=GOLD, padding=6)
        style.map('Treeview', background=[('selected', '#70562f')], foreground=[('selected', '#ffffff')])
        style.configure('Status.TLabel', background='#17130f', foreground=GOLD)

    def make_attributes(self):
        """Show only confirmed, bounded actor fields; derived totals can be edited explicitly."""
        canvas = tk.Canvas(self.attributes, bg=BACKGROUND, highlightthickness=0)
        scrollbar = ttk.Scrollbar(self.attributes, orient='vertical', command=canvas.yview)
        canvas.configure(yscrollcommand=scrollbar.set)
        canvas.pack(side='left', fill='both', expand=True); scrollbar.pack(side='right', fill='y')
        form = ttk.Frame(canvas); window = canvas.create_window(0, 0, anchor='nw', window=form)
        form.bind('<Configure>', lambda _event: canvas.configure(scrollregion=canvas.bbox('all')))
        canvas.bind('<Configure>', lambda event: canvas.itemconfigure(window, width=event.width))
        self.root.bind_all('<MouseWheel>', lambda event: canvas.yview_scroll(-int(event.delta / 120), 'units') if self.tabs.select() == str(self.attributes) else None)
        ttk.Label(form, text='金币、基础属性与战斗数值', style='Subtitle.TLabel').grid(row=0, column=0, columnspan=6, sticky='w', pady=(0, 14))
        for index, field in enumerate(FIELDS):
            row, column = index // 3 + 1, index % 3 * 2
            ttk.Label(form, text=field.label).grid(row=row, column=column, sticky='w', padx=(0, 8), pady=8)
            ttk.Entry(form, textvariable=self.variables[field.key], width=12).grid(row=row, column=column + 1, sticky='ew', padx=(0, 24), pady=8)
        for column in (1, 3, 5): form.columnconfigure(column, weight=1)
        row = len(FIELDS) // 3 + 2
        ttk.Button(form, text='补满生命与能量', command=self.fill_resources).grid(row=row, column=0, columnspan=2, sticky='w', pady=16)
        ttk.Button(form, text='修复战斗溢出数值', command=self.repair_combat).grid(row=row, column=2, columnspan=3, sticky='w', pady=16)
        ttk.Label(form, text='一键满级会同步经验、升级奖励点、命中和资源上限；不自动分配基础属性或学习技能。\n攻防等数值会在换装时重算；任务与剧情保留。当前生命／能量不能超过本次设置的上限。', wraplength=840).grid(row=row + 1, column=0, columnspan=6, sticky='w')

    def make_items(self):
        """Pair a searchable original-item catalog with the actor's actual inventory."""
        ttk.Label(self.items, text='选择物品 → 放入背包 → 回到游戏正常装备', style='Subtitle.TLabel').pack(anchor='w')
        ttk.Label(self.items, text='装备有等级和属性要求；背包里的随机装备会保留，不会被替换为普通模板。').pack(anchor='w', pady=(6, 12))
        filters = ttk.Frame(self.items); filters.pack(fill='x')
        self.search = tk.StringVar(); self.group = tk.StringVar(value='武器')
        ttk.Label(filters, text='搜索').pack(side='left')
        ttk.Entry(filters, textvariable=self.search, width=23).pack(side='left', padx=8)
        ttk.Combobox(filters, textvariable=self.group, state='readonly', width=15,
                     values=['全部', '武器', '护甲／饰品', '药水', '宝石', '卷轴', '任务物品']).pack(side='left')
        ttk.Label(filters, text='数量').pack(side='left', padx=(18, 5))
        self.add_quantity = tk.StringVar(value='1')
        ttk.Entry(filters, textvariable=self.add_quantity, width=6).pack(side='left')
        ttk.Button(filters, text='放入背包', command=self.add_selected_item).pack(side='right')
        panes = ttk.Panedwindow(self.items, orient='horizontal'); panes.pack(fill='both', expand=True, pady=12)
        left = ttk.Frame(panes); right = ttk.Frame(panes); panes.add(left, weight=1); panes.add(right, weight=1)
        self.catalog_tree = self.make_tree(left, ('名称', '类别', '等级', '体格'), (155, 85, 50, 50))
        self.bag_label = tk.StringVar(value='背包 0 / 51')
        ttk.Label(right, textvariable=self.bag_label).pack(anchor='w', pady=(0, 5))
        self.bag_tree = self.make_tree(right, ('物品', '数量'), (230, 60))
        bottom = ttk.Frame(right); bottom.pack(fill='x', pady=(10, 0))
        self.stack_quantity = tk.StringVar(value='1')
        ttk.Entry(bottom, textvariable=self.stack_quantity, width=7).pack(side='left')
        ttk.Button(bottom, text='更新数量', command=self.change_quantity).pack(side='left', padx=6)
        ttk.Button(bottom, text='移出背包', command=lambda: self.change_quantity(remove=True)).pack(side='right')
        self.bag_tree.bind('<<TreeviewSelect>>', self.select_stack)
        self.search.trace_add('write', lambda *_: self.refresh_catalog())
        self.group.trace_add('write', lambda *_: self.refresh_catalog())
        self.refresh_catalog()

    def make_tree(self, parent, columns, widths):
        """Build a scrolled table with stable row identifiers for catalog/inventory operations."""
        frame = ttk.Frame(parent); frame.pack(fill='both', expand=True)
        tree = ttk.Treeview(frame, columns=columns, show='headings', selectmode='browse')
        scrollbar = ttk.Scrollbar(frame, orient='vertical', command=tree.yview)
        tree.configure(yscrollcommand=scrollbar.set)
        tree.pack(side='left', fill='both', expand=True); scrollbar.pack(side='right', fill='y')
        for name, width in zip(columns, widths):
            tree.heading(name, text=name); tree.column(name, width=width, minwidth=40, stretch=True)
        return tree

    def make_equipped(self):
        """Display the original equipment without rewriting its combat/animation caches."""
        ttk.Label(self.equipped, text='当前装备', style='Subtitle.TLabel').pack(anchor='w', pady=(0, 8))
        ttk.Label(self.equipped, text='这里显示存档原有装备。新增武器与护甲请放入背包，在游戏里完成更换。').pack(anchor='w', pady=(0, 12))
        self.equipped_tree = self.make_tree(self.equipped, ('部位', '物品'), (150, 500))

    def mark_dirty(self, *_):
        """Track edits after loading without writing the source file."""
        if self.document: self.dirty = True

    def confirm_discard(self):
        """Allow navigation to discard only after an explicit user choice."""
        return not self.dirty or messagebox.askyesno('未保存的修改', '放弃未保存的修改？', parent=self.root)

    def open_file(self):
        """Choose a save; no existing file is changed merely by opening it."""
        if not self.confirm_discard(): return
        base = Path(sys.executable if getattr(sys, 'frozen', False) else __file__).resolve().parent
        candidates = [base / 'data', base.parent / 'data', Path.cwd() / 'data', Path.cwd()]
        initial = next(path for path in candidates if path.is_dir())
        path = filedialog.askopenfilename(parent=self.root, title='打开使命存档', initialdir=initial,
                                          filetypes=[('使命存档', '*.lysav'), ('备份', '*.bak'), ('所有文件', '*')])
        if path: self.load(path)

    def load(self, path):
        """Replace the in-memory document only after the new input validates."""
        try: document = SaveDocument.load(path)
        except (OSError, ValueError) as error:
            messagebox.showerror('无法打开存档', str(error), parent=self.root); return
        self.document = document; self.slot_numbers = document.active_slots()
        self.actor_box['values'] = [f'角色 {slot + 1} · ' + ('男主角' if document.read_word(slot, 0) == 3004 else '女主角' if document.read_word(slot, 0) == 3103 else f'同伴 #{document.read_word(slot, 0)}') for slot in self.slot_numbers]
        self.actor_box.current(0); self.slot = self.slot_numbers[0]
        self.max_level_button.state(['!disabled'])
        self.path_text.set(str(document.path)); self.show_actor(); self.dirty = False
        self.status.set('已读取原档。修改只保存在内存，点击保存后才写入文件。')
        if self.document.combat_repairs(self.slot):
            self.status.set('发现过高或溢出的战斗数值，可能造成零伤害。请在角色属性页点击“修复战斗溢出数值”。')

    def select_actor(self, _event=None):
        """Validate the previous actor's pending edits before switching characters."""
        try: self.apply_fields()
        except ValueError as error:
            self.actor_box.current(self.slot_numbers.index(self.slot))
            messagebox.showerror('属性未应用', str(error), parent=self.root); return
        self.slot = self.slot_numbers[self.actor_box.current()]; was_dirty = self.dirty
        self.show_actor(); self.dirty = was_dirty

    def show_actor(self):
        """Refresh all panels from the selected actor without discarding other actors' edits."""
        for key, value in self.document.values(self.slot).items(): self.variables[key].set(str(value))
        self.summary.set(f'等级 {self.document.read_word(self.slot, 0x38)}  ·  原版存档格式')
        self.refresh_bag(); self.equipped_tree.delete(*self.equipped_tree.get_children())
        for index in range(10):
            item = self.document.read_word(self.slot, 8 + index * 2)
            self.equipped_tree.insert('', 'end', values=(SLOT_NAMES[index + 1], item_name(item, self.catalog)))

    def apply_fields(self):
        """Validate changed values together so unchanged legacy outliers are preserved."""
        if not self.document: raise ValueError('请先打开存档。')
        original = self.document.values(self.slot); edits = {}
        for field in FIELDS:
            try: value = int(self.variables[field.key].get())
            except ValueError: raise ValueError(field.label + '必须是整数。') from None
            if value != original[field.key]: edits[field.key] = value
        self.document.update(self.slot, edits)

    def fill_resources(self):
        """Fill current resources using the displayed maximums; leave actual writing to Save."""
        if not self.document: return
        for current, maximum in [('health', 'max_health'), ('spirit', 'max_spirit'), ('skill', 'max_skill')]:
            self.variables[current].set(self.variables[maximum].get())

    def maximize_level(self):
        """Apply pending edits, then stage the original level rewards without writing a file."""
        if not self.document: return
        try:
            self.apply_fields()
            changed = self.document.maximize_level(self.slot)
        except ValueError as error:
            messagebox.showerror('满级未完成', str(error), parent=self.root); return
        was_dirty = self.dirty
        self.show_actor(); self.dirty = was_dirty or changed
        self.status.set('已设为 99 级，经验与升级奖励已同步。点击“保存并备份”后生效。' if changed
                        else '当前角色已经是 99 级，未重复发放奖励点。')

    def repair_combat(self):
        """Repair the displayed cache values, leaving the source file unchanged until Save."""
        if not self.document: return
        # Keep pending edits visible. Validation occurs after the unsafe fields have been bounded.
        try:
            displayed={key:int(variable.get()) for key,variable in self.variables.items()}
            for key, value in self.document.combat_repairs(self.slot,displayed).items():
                self.variables[key].set(str(value))
            self.apply_fields()
        except ValueError as error:
            messagebox.showerror('修复未完成', str(error), parent=self.root); return
        self.status.set('已限制攻击至 16000、资源与防御至 30000，为暴击和装备加成留出空间。请保存并备份。')

    def refresh_catalog(self):
        """Search by the original Chinese name or numeric item ID."""
        self.catalog_tree.delete(*self.catalog_tree.get_children())
        query = self.search.get().strip().lower(); group = self.group.get()
        for item in self.catalog.values():
            if group != '全部' and item['group'] != group: continue
            if query and query not in item['name'].lower() and query not in str(item['id']): continue
            self.catalog_tree.insert('', 'end', iid=str(item['id']), values=(item['name'], item['group'], item['required_level'], item['required_physique']))

    def refresh_bag(self):
        """Refresh inventory rows, retaining the actual record index for quantity changes."""
        self.bag_tree.delete(*self.bag_tree.get_children())
        if not self.document: return
        used = 0
        for index, (quantity, item) in enumerate(self.document.inventory(self.slot)):
            if not quantity or not item: continue
            used += 1; self.bag_tree.insert('', 'end', iid=str(index), values=(item_name(item, self.catalog), quantity))
        self.bag_label.set(f'背包 {used} / 51')

    def add_selected_item(self):
        """Insert a chosen original item and mark the document dirty."""
        try:
            if not self.document: raise ValueError('请先打开存档。')
            selected = self.catalog_tree.selection()
            if not selected: raise ValueError('请先选择一种物品。')
            item = int(selected[0]); quantity = int(self.add_quantity.get())
            self.document.add_item(self.slot, item, quantity, self.catalog)
        except (ValueError, OSError) as error:
            messagebox.showerror('未添加物品', str(error), parent=self.root); return
        self.dirty = True; self.refresh_bag()
        self.status.set('已放入背包：' + item_name(item, self.catalog) + '。保存后到游戏里装备。')

    def select_stack(self, _event=None):
        """Show the exact selected stack amount rather than reusing the previous row's value."""
        selected = self.bag_tree.selection()
        if selected and self.document: self.stack_quantity.set(str(self.document.inventory(self.slot)[int(selected[0])][0]))

    def change_quantity(self, remove=False):
        """Edit or remove a selected stack, leaving other item records intact."""
        try:
            if not self.document or not self.bag_tree.selection(): raise ValueError('请先选择背包中的物品。')
            index = int(self.bag_tree.selection()[0]); quantity = 0 if remove else int(self.stack_quantity.get())
            self.document.set_quantity(self.slot, index, quantity)
        except ValueError as error:
            messagebox.showerror('数量未修改', str(error), parent=self.root); return
        self.dirty = True; self.refresh_bag()

    def save(self, save_as=False):
        """Write explicit edits with backup and external-change detection, preserving unsaved work on failure."""
        try:
            self.apply_fields()
            target = self.document.path
            if save_as:
                name = filedialog.asksaveasfilename(parent=self.root, title='另存为使命存档',
                    initialdir=target.parent, initialfile=target.name, defaultextension='.lysav', filetypes=[('使命存档', '*.lysav')])
                if not name: return
                target = Path(name)
            backup = self.document.save(target)
        except (ValueError, OSError) as error:
            messagebox.showerror('保存未完成', str(error), parent=self.root); return
        self.dirty = False; self.path_text.set(str(self.document.path))
        self.status.set('已保存：' + self.document.path.name + ('  ·  原档备份：' + backup.name if backup else '  ·  原文件保留'))

    def close(self):
        """Do not discard an edited document when closing without a decision."""
        if self.confirm_discard(): self.root.destroy()


def main():
    """Run without Python dependencies beyond the standard desktop Tk installation."""
    parser = argparse.ArgumentParser(description='使命 HD 本地存档修改器')
    parser.add_argument('--save', type=Path, help='启动后只读打开指定存档')
    parser.add_argument('--self-test-report', type=Path, help='检查打包组件并输出结果，不修改存档')
    arguments = parser.parse_args()
    root = tk.Tk()
    if arguments.self_test_report: root.withdraw()
    editor = Editor(root, arguments.save)
    if arguments.self_test_report:
        root.update_idletasks()
        report = {'complete': True, 'frozen': bool(getattr(sys, 'frozen', False)),
                  'title': root.title(), 'catalog_items': len(editor.catalog), 'fields': len(FIELDS),
                  'tabs': len(editor.tabs.tabs()), 'tcl_version': root.tk.eval('info patchlevel'),
                  'max_level': MAX_LEVEL, 'max_level_action': editor.max_level_button.cget('text') == '一键满级（99级）',
                  'combat_repair_action': callable(editor.repair_combat)}
        arguments.self_test_report.write_text(json.dumps(report, ensure_ascii=False, indent=2) + '\n', encoding='utf-8')
        root.destroy(); return
    root.mainloop()
