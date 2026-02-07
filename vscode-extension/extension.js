const vscode = require('vscode');

// ============================================================================
// Function Documentation Database
// ============================================================================

const NOVA_FUNCTIONS = {
	// Print functions
	'print': {
		signature: 'print(str: string)',
		description: 'Affiche une chaîne de caractères sans retour à la ligne.',
		params: [{ name: 'str', type: 'string', description: 'La chaîne à afficher' }],
		returns: 'void'
	},
	'print_color': {
		signature: 'print_color(str: string, color: NovaColor)',
		description: 'Affiche une chaîne avec une couleur ANSI.',
		params: [
			{ name: 'str', type: 'string', description: 'La chaîne à afficher' },
			{ name: 'color', type: 'NovaColor', description: 'Couleur: COLOR_DEFAULT (bleu), COLOR_SUCCESS (vert), COLOR_WARNING (orange), COLOR_ERROR (rouge), COLOR_INFO (cyan), COLOR_MUTED (gris)' }
		],
		returns: 'void'
	},
	'println': {
		signature: 'println(str: string)',
		description: 'Affiche une chaîne de caractères avec retour à la ligne.',
		params: [{ name: 'str', type: 'string', description: 'La chaîne à afficher' }],
		returns: 'void'
	},
	'println_color': {
		signature: 'println_color(str: string, color: NovaColor)',
		description: 'Affiche une chaîne avec couleur et retour à la ligne.',
		params: [
			{ name: 'str', type: 'string', description: 'La chaîne à afficher' },
			{ name: 'color', type: 'NovaColor', description: 'Couleur ANSI' }
		],
		returns: 'void'
	},
	'print_int': {
		signature: 'print_int(value: int)',
		description: 'Affiche un entier avec retour à la ligne.',
		params: [{ name: 'value', type: 'int', description: 'L\'entier à afficher' }],
		returns: 'void'
	},
	'print_int_color': {
		signature: 'print_int_color(value: int, color: NovaColor)',
		description: 'Affiche un entier avec une couleur.',
		params: [
			{ name: 'value', type: 'int', description: 'L\'entier à afficher' },
			{ name: 'color', type: 'NovaColor', description: 'Couleur ANSI' }
		],
		returns: 'void'
	},
	'print_float': {
		signature: 'print_float(value: float)',
		description: 'Affiche un nombre flottant avec retour à la ligne.',
		params: [{ name: 'value', type: 'float', description: 'Le flottant à afficher' }],
		returns: 'void'
	},
	'print_float_color': {
		signature: 'print_float_color(value: float, color: NovaColor)',
		description: 'Affiche un flottant avec une couleur.',
		params: [
			{ name: 'value', type: 'float', description: 'Le flottant à afficher' },
			{ name: 'color', type: 'NovaColor', description: 'Couleur ANSI' }
		],
		returns: 'void'
	},
	'print_bool': {
		signature: 'print_bool(value: bool)',
		description: 'Affiche un booléen ("true" ou "false") avec retour à la ligne.',
		params: [{ name: 'value', type: 'bool', description: 'Le booléen à afficher' }],
		returns: 'void'
	},
	'print_bool_color': {
		signature: 'print_bool_color(value: bool, color: NovaColor)',
		description: 'Affiche un booléen avec une couleur.',
		params: [
			{ name: 'value', type: 'bool', description: 'Le booléen à afficher' },
			{ name: 'color', type: 'NovaColor', description: 'Couleur ANSI' }
		],
		returns: 'void'
	},

	// Logging functions
	'print_log': {
		signature: 'print_log(str: string, format: NovaDateFormat)',
		description: 'Affiche un message avec horodatage.',
		params: [
			{ name: 'str', type: 'string', description: 'Le message à logger' },
			{ name: 'format', type: 'NovaDateFormat', description: 'Format de date: DATE_EU (DD/MM/YYYY), DATE_US (MM/DD/YYYY), DATE_ISO (YYYY-MM-DD), DATE_TIMESTAMP (Unix)' }
		],
		returns: 'void'
	},
	'print_log_color': {
		signature: 'print_log_color(str: string, format: NovaDateFormat, color: NovaColor)',
		description: 'Affiche un message avec horodatage et couleur.',
		params: [
			{ name: 'str', type: 'string', description: 'Le message à logger' },
			{ name: 'format', type: 'NovaDateFormat', description: 'Format de date' },
			{ name: 'color', type: 'NovaColor', description: 'Couleur ANSI' }
		],
		returns: 'void'
	},
	'log_info': {
		signature: 'log_info(str: string)',
		description: 'Affiche un message d\'information (cyan) avec horodatage ISO et icône ℹ.',
		params: [{ name: 'str', type: 'string', description: 'Le message d\'info' }],
		returns: 'void'
	},
	'log_success': {
		signature: 'log_success(str: string)',
		description: 'Affiche un message de succès (vert) avec horodatage ISO et icône ✓.',
		params: [{ name: 'str', type: 'string', description: 'Le message de succès' }],
		returns: 'void'
	},
	'log_warning': {
		signature: 'log_warning(str: string)',
		description: 'Affiche un avertissement (orange) avec horodatage ISO et icône ⚠.',
		params: [{ name: 'str', type: 'string', description: 'Le message d\'avertissement' }],
		returns: 'void'
	},
	'log_error': {
		signature: 'log_error(str: string)',
		description: 'Affiche une erreur (rouge) avec horodatage ISO et icône ✗.',
		params: [{ name: 'str', type: 'string', description: 'Le message d\'erreur' }],
		returns: 'void'
	},

	// Hex color printing
	'print_hex_color': {
		signature: 'print_hex_color(str: string, hex: string)',
		description: 'Affiche une chaîne avec une couleur hexadécimale personnalisée.',
		params: [
			{ name: 'str', type: 'string', description: 'La chaîne à afficher' },
			{ name: 'hex', type: 'string', description: 'Couleur hex (ex: "#FF5733" ou "FF5733")' }
		],
		returns: 'void'
	},
	'println_hex_color': {
		signature: 'println_hex_color(str: string, hex: string)',
		description: 'Affiche une chaîne avec couleur hex et retour à la ligne.',
		params: [
			{ name: 'str', type: 'string', description: 'La chaîne à afficher' },
			{ name: 'hex', type: 'string', description: 'Couleur hex (ex: "#00FF00")' }
		],
		returns: 'void'
	},

	// Conversion functions
	'int_to_string': {
		signature: 'int_to_string(value: int) -> string',
		description: 'Convertit un entier en chaîne de caractères.',
		params: [{ name: 'value', type: 'int', description: 'L\'entier à convertir' }],
		returns: 'string'
	},
	'float_to_string': {
		signature: 'float_to_string(value: float) -> string',
		description: 'Convertit un flottant en chaîne de caractères.',
		params: [{ name: 'value', type: 'float', description: 'Le flottant à convertir' }],
		returns: 'string'
	},
	'bool_to_string': {
		signature: 'bool_to_string(value: bool) -> string',
		description: 'Convertit un booléen en chaîne ("true" ou "false").',
		params: [{ name: 'value', type: 'bool', description: 'Le booléen à convertir' }],
		returns: 'string'
	},
	'input': {
		signature: 'input(prompt: string) -> string',
		description: 'Affiche un prompt et lit une ligne depuis stdin.',
		params: [{ name: 'prompt', type: 'string', description: 'Le texte à afficher avant la saisie' }],
		returns: 'string'
	}
};

// Keywords for autocompletion
const NOVA_KEYWORDS = [
	'fn', 'var', 'const', 'if', 'else', 'while', 'for', 'return',
	'break', 'continue', 'class', 'interface', 'extends', 'implements',
	'import', 'export', 'new', 'self', 'super', 'public', 'private', 'static',
	'true', 'false', 'null'
];

const NOVA_TYPES = ['int', 'float', 'bool', 'char', 'string', 'void'];

const NOVA_COLORS = [
	{ name: 'COLOR_DEFAULT', description: 'Bleu (par défaut)' },
	{ name: 'COLOR_SUCCESS', description: 'Vert (succès)' },
	{ name: 'COLOR_WARNING', description: 'Orange (avertissement)' },
	{ name: 'COLOR_ERROR', description: 'Rouge (erreur)' },
	{ name: 'COLOR_INFO', description: 'Cyan (information)' },
	{ name: 'COLOR_MUTED', description: 'Gris (atténué)' }
];

const NOVA_DATE_FORMATS = [
	{ name: 'DATE_EU', description: 'Format européen: DD/MM/YYYY HH:MM:SS' },
	{ name: 'DATE_US', description: 'Format américain: MM/DD/YYYY HH:MM:SS' },
	{ name: 'DATE_ISO', description: 'Format ISO: YYYY-MM-DD HH:MM:SS' },
	{ name: 'DATE_TIMESTAMP', description: 'Unix timestamp' }
];

// ============================================================================
// Extension Activation
// ============================================================================

function activate(context) {
	console.log('Nova Language extension is now active!');

	// Register completion provider
	const completionProvider = vscode.languages.registerCompletionItemProvider(
		'nova',
		{
			provideCompletionItems(document, position) {
				const linePrefix = document.lineAt(position).text.substr(0, position.character);
				const completions = [];

				// Add function completions
				for (const [name, info] of Object.entries(NOVA_FUNCTIONS)) {
					const item = new vscode.CompletionItem(name, vscode.CompletionItemKind.Function);
					item.detail = info.signature;
					item.documentation = new vscode.MarkdownString(info.description);

					// Create snippet with placeholders
					const params = info.params.map((p, i) => `\${${i + 1}:${p.name}}`).join(', ');
					item.insertText = new vscode.SnippetString(`${name}(${params})`);

					completions.push(item);
				}

				// Add keyword completions
				for (const keyword of NOVA_KEYWORDS) {
					const item = new vscode.CompletionItem(keyword, vscode.CompletionItemKind.Keyword);
					completions.push(item);
				}

				// Add type completions
				for (const type of NOVA_TYPES) {
					const item = new vscode.CompletionItem(type, vscode.CompletionItemKind.TypeParameter);
					item.detail = 'Type Nova';
					completions.push(item);
				}

				// Add color constants
				for (const color of NOVA_COLORS) {
					const item = new vscode.CompletionItem(color.name, vscode.CompletionItemKind.EnumMember);
					item.detail = color.description;
					completions.push(item);
				}

				// Add date format constants
				for (const format of NOVA_DATE_FORMATS) {
					const item = new vscode.CompletionItem(format.name, vscode.CompletionItemKind.EnumMember);
					item.detail = format.description;
					completions.push(item);
				}

				// Sized int completions
				for (const bits of [1, 8, 16, 32, 64]) {
					const item = new vscode.CompletionItem(`int[${bits}]`, vscode.CompletionItemKind.TypeParameter);
					item.detail = bits === 1 ? 'bool (1 bit)' : `Entier ${bits} bits`;
					completions.push(item);
				}

				return completions;
			}
		},
		'' // Trigger on any character
	);

	// Register hover provider
	const hoverProvider = vscode.languages.registerHoverProvider('nova', {
		provideHover(document, position) {
			const range = document.getWordRangeAtPosition(position);
			if (!range) return;

			const word = document.getText(range);

			// Check if it's a known function
			if (NOVA_FUNCTIONS[word]) {
				const info = NOVA_FUNCTIONS[word];
				const md = new vscode.MarkdownString();

				md.appendCodeblock(info.signature, 'nova');
				md.appendMarkdown('\n\n' + info.description + '\n\n');

				if (info.params.length > 0) {
					md.appendMarkdown('**Paramètres:**\n');
					for (const param of info.params) {
						md.appendMarkdown(`- \`${param.name}\`: *${param.type}* — ${param.description}\n`);
					}
				}

				if (info.returns && info.returns !== 'void') {
					md.appendMarkdown(`\n**Retourne:** \`${info.returns}\``);
				}

				return new vscode.Hover(md);
			}

			// Check color constants
			const color = NOVA_COLORS.find(c => c.name === word);
			if (color) {
				const md = new vscode.MarkdownString();
				md.appendMarkdown(`**${color.name}**\n\n${color.description}`);
				return new vscode.Hover(md);
			}

			// Check date format constants
			const format = NOVA_DATE_FORMATS.find(f => f.name === word);
			if (format) {
				const md = new vscode.MarkdownString();
				md.appendMarkdown(`**${format.name}**\n\n${format.description}`);
				return new vscode.Hover(md);
			}

			// Check keywords
			if (NOVA_KEYWORDS.includes(word)) {
				return new vscode.Hover(new vscode.MarkdownString(`**Mot-clé Nova:** \`${word}\``));
			}

			// Check types
			if (NOVA_TYPES.includes(word)) {
				const typeInfo = {
					'int': 'Entier 64 bits (peut être dimensionné: int[8], int[16], int[32], int[64])',
					'float': 'Nombre à virgule flottante 64 bits (double)',
					'bool': 'Booléen (true/false)',
					'char': 'Caractère unique',
					'string': 'Chaîne de caractères UTF-8',
					'void': 'Absence de valeur (pour fonctions sans retour)'
				};
				return new vscode.Hover(new vscode.MarkdownString(`**Type Nova:** \`${word}\`\n\n${typeInfo[word]}`));
			}
		}
	});

	// Register signature help provider
	const signatureProvider = vscode.languages.registerSignatureHelpProvider(
		'nova',
		{
			provideSignatureHelp(document, position) {
				const lineText = document.lineAt(position).text;
				const textBefore = lineText.substr(0, position.character);

				// Find the function name before the opening parenthesis
				const match = textBefore.match(/(\w+)\s*\([^)]*$/);
				if (!match) return;

				const funcName = match[1];
				if (!NOVA_FUNCTIONS[funcName]) return;

				const info = NOVA_FUNCTIONS[funcName];
				const sigHelp = new vscode.SignatureHelp();

				const sig = new vscode.SignatureInformation(info.signature, info.description);
				sig.parameters = info.params.map(p =>
					new vscode.ParameterInformation(`${p.name}: ${p.type}`, p.description)
				);

				sigHelp.signatures = [sig];
				sigHelp.activeSignature = 0;

				// Count commas to determine active parameter
				const afterParen = textBefore.substring(textBefore.lastIndexOf('(') + 1);
				sigHelp.activeParameter = (afterParen.match(/,/g) || []).length;

				return sigHelp;
			}
		},
		'(', ',' // Trigger characters
	);

	context.subscriptions.push(completionProvider, hoverProvider, signatureProvider);
}

function deactivate() { }

module.exports = { activate, deactivate };
